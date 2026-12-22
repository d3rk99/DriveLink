//! network.public.json for the Windows Travel Helper (Companion/): the servers of this network and their client mods,
//! made from what the hub knows, so server owners don't have to write it by hand (community, 2026-12).
//! Read by Companion/Helper/Setup.cs (PilotSetup.Resolve) and Program.cs (Protocol.Preflight / Validate / VerifyArrival).
use crate::config::ServerEntry;
use crate::mod_policy::ClientMod;
use serde_json::{json, Map, Value};

const DRIVELINK: u64 = 3824238331;
const ZEN_LOGIN: u64 = 2924719512;
const NAMALSK_ISLAND: u64 = 2289456201;
const NAMALSK_SURVIVAL: u64 = 2289461232;

/// One server's place in the file, or why it can't have one.
pub struct Entry {
    pub id: String,
    pub name: String,
    pub destination: Option<Value>,
    pub mod_names: Vec<(String, String)>,
    pub problems: Vec<String>,
    pub warnings: Vec<String>,
}

fn is_private(host: &str) -> bool {
    host.eq_ignore_ascii_case("localhost")
        || host.parse::<std::net::Ipv4Addr>().map(|a| a.is_private() || a.is_loopback() || a.is_link_local()).unwrap_or(false)
}

/// `mods`: the server's own report (Steam query), in the order it gives them = the reverse of its -mod= line.
pub fn entry(s: &ServerEntry, mods: Result<&[ClientMod], String>) -> Entry {
    let mut e = Entry { id: s.id.clone(), name: s.name.clone(), destination: None, mod_names: vec![], problems: vec![], warnings: vec![] };
    let host = if s.public_host.is_empty() { &s.lan_host } else { &s.public_host };
    if host.is_empty() || !host.chars().all(|c| c.is_alphanumeric() || c == '.' || c == '-') {
        e.problems.push("Its address must be an IPv4 address or a domain name, without a port. Edit the server above.".into());
    } else if is_private(host) {
        e.warnings.push(format!("{host} only works on your own network. For players from the internet, fill in its public address."));
    }
    if s.port < 1024 {
        e.problems.push("Its game port must be 1024 or higher.".into());
    }
    if s.query_port < 1024 {
        e.problems.push("Its Steam query port is not known yet. Start the server and wait until it is online here.".into());
    }
    if !s.password.is_empty() {
        e.warnings.push("It has a join password, which the helper doesn't fill in for players.".into());
    }
    let has = |mods: &[ClientMod], id: u64| mods.iter().any(|m| m.id == id);
    match mods {
        Err(reason) => e.problems.push(reason),
        Ok(mods) => {
            for m in mods.iter().filter(|m| m.id == 0) {
                e.problems.push(format!("The mod \"{}\" has no Workshop ID. The helper can only load client mods from the Steam Workshop.", m.name));
            }
            if !has(mods, DRIVELINK) {
                e.problems.push("DriveLink from the Workshop is not in its client mods.".into());
            }
            if e.problems.is_empty() {
                let refs: Vec<String> = mods.iter().rev().map(|m| format!("workshop:{}", m.id)).collect();
                e.mod_names = refs.iter().cloned().zip(mods.iter().rev().map(|m| m.name.clone())).collect();
                let mut d = json!({
                    "id": s.id, "name": s.name, "host": host, "port": s.port, "queryPort": s.query_port,
                    "zen": has(mods, ZEN_LOGIN),
                    "namalskIsland": has(mods, NAMALSK_ISLAND) || s.world.eq_ignore_ascii_case("namalsk"),
                    "namalskSurvival": has(mods, NAMALSK_SURVIVAL),
                    "modRefs": refs,
                });
                if !s.world.is_empty() {
                    d["world"] = json!(s.world);
                }
                e.destination = Some(d);
            }
        }
    }
    e
}

/// The file itself. Every listed server must be ready, and the helper needs at least two.
pub fn file(entries: &[Entry]) -> Result<Value, String> {
    if let Some(e) = entries.iter().find(|e| e.destination.is_none()) {
        return Err(format!("{}: {}", e.name, e.problems.join(" ")));
    }
    if entries.len() < 2 {
        return Err("The helper needs at least two servers.".into());
    }
    let mut names = Map::new();
    for (k, v) in entries.iter().flat_map(|e| &e.mod_names) {
        if !v.trim().is_empty() {
            names.insert(k.clone(), json!(v));
        }
    }
    let destinations: Vec<&Value> = entries.iter().filter_map(|e| e.destination.as_ref()).collect();
    Ok(json!({"schema": 1, "name": "DriveLink network", "destinations": destinations, "modNames": names}))
}

#[cfg(test)]
mod tests {
    use super::*;

    fn server(id: &str, host: &str) -> ServerEntry {
        ServerEntry { id: id.into(), name: format!("Test {id}"), public_host: host.into(), port: 2302, query_port: 27016, world: "enoch".into(), ..Default::default() }
    }
    fn m(id: u64, name: &str) -> ClientMod {
        ClientMod { id, hash: 1, name: name.into() }
    }

    #[test]
    fn mods_come_out_in_load_order() {
        let mods = [m(DRIVELINK, "DriveLink"), m(5, "Five"), m(9, "Nine")];
        let e = entry(&server("a", "play.example.com"), Ok(&mods));
        assert_eq!(e.destination.unwrap()["modRefs"], json!(["workshop:9", "workshop:5", "workshop:3824238331"]));
        assert!(e.warnings.is_empty());
    }

    #[test]
    fn special_mods_set_their_flags() {
        let mods = [m(DRIVELINK, "DriveLink"), m(ZEN_LOGIN, "Zen"), m(NAMALSK_SURVIVAL, "NS"), m(NAMALSK_ISLAND, "NI")];
        let d = entry(&server("a", "1.2.3.4"), Ok(&mods)).destination.unwrap();
        assert!(d["zen"] == true && d["namalskIsland"] == true && d["namalskSurvival"] == true);
        let d = entry(&server("a", "1.2.3.4"), Ok(&mods[..1])).destination.unwrap();
        assert!(d["zen"] == false && d["namalskIsland"] == false && d["namalskSurvival"] == false);
    }

    #[test]
    fn what_the_helper_would_refuse_is_a_problem() {
        let good = [m(DRIVELINK, "DriveLink")];
        for (s, mods) in [
            (server("a", ""), Ok(&good[..])),
            (server("a", "1.2.3.4:2302"), Ok(&good[..])),
            (ServerEntry { query_port: 0, ..server("a", "1.2.3.4") }, Ok(&good[..])),
            (server("a", "1.2.3.4"), Err("query timed out".to_string())),
            (server("a", "1.2.3.4"), Ok(&[m(DRIVELINK, "DriveLink"), m(0, "@MyPack")][..])),
            (server("a", "1.2.3.4"), Ok(&[m(7, "Other")][..])),
        ] {
            let e = entry(&s, mods);
            assert!(e.destination.is_none() && !e.problems.is_empty());
        }
    }

    #[test]
    fn passwords_stay_out_and_private_addresses_warn() {
        let s = ServerEntry { password: "hunter2".into(), lan_host: "192.168.1.5".into(), ..server("a", "") };
        let e = entry(&s, Ok(&[m(DRIVELINK, "DriveLink")]));
        assert_eq!(e.warnings.len(), 2);
        assert!(!e.destination.unwrap().to_string().contains("hunter2"));
    }

    #[test]
    fn a_file_needs_two_ready_servers() {
        let good = [m(DRIVELINK, "DriveLink")];
        let a = || entry(&server("a", "1.2.3.4"), Ok(&good));
        assert!(file(&[a()]).is_err());
        assert!(file(&[a(), entry(&server("b", "1.2.3.4"), Err("down".into()))]).unwrap_err().contains("down"));
        let f = file(&[a(), entry(&server("b", "1.2.3.4"), Ok(&good))]).unwrap();
        assert_eq!(f["schema"], 1);
        assert_eq!(f["destinations"].as_array().unwrap().len(), 2);
        assert_eq!(f["modNames"]["workshop:3824238331"], "DriveLink");
    }
}
