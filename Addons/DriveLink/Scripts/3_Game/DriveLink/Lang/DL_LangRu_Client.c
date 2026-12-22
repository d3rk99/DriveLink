// DriveLink Russian texts: client screens (guide, menus, HUD, film). Keys are the English text as shown.
class DL_LangRu_Client
{
	static void Fill(DL_Lang L)
	{
		Fill1(L);
		Fill2(L);
		Fill3(L);
	}

	// the travel guide: frame, pages and their paragraphs
	protected static void Fill1(DL_Lang L)
	{
		L.Add("DriveLink travel guide", "Путеводитель DriveLink");
		L.Add("DRIVELINK TRAVEL GUIDE", "ПУТЕВОДИТЕЛЬ DRIVELINK");
		L.Add("Close", "Закрыть");
		L.Add("< Back", "< Назад");
		L.Add("Next >", "Далее >");
		L.Add("Page {n} of {total}", "Страница {n} из {total}");
		L.Add("Language", "Язык");
		L.Add("Language: {lang}", "Язык: {lang}");
		L.Add("Auto (game language)", "Авто (язык игры)");
		L.Add("Automatic (game language)", "Авто (язык игры)");
		L.Add("What is DriveLink", "Что такое DriveLink");
		L.Add("What is DriveLink?", "Что такое DriveLink?");
		L.Add("DriveLink links DayZ servers, and their maps, into one big world.", "DriveLink объединяет серверы DayZ и их карты в один большой мир.");
		L.Add("Walk, drive, ride or sail out through a leaving zone at the edge of a map and you arrive on the next server: with your character, everything you carry, your car and your crew.", "Пройдите, проедьте или проплывите через зону выезда на краю карты, и вы прибудете на следующий сервер: со своим персонажем, всем, что у вас с собой, своей машиной и экипажем.");
		L.Add("Your character is only ever on one server at a time. While you are on the road, the hub (the server network's travel office) holds you until you arrive.", "Ваш персонаж всегда находится только на одном сервере. Пока вы в пути, хаб (бюро путешествий сети серверов) держит вас у себя до прибытия.");
		L.Add("The road between maps is not free. Depending on the server it costs food, water and fuel, it can take time, and things can happen on the way. This guide shows you how a trip works and what to bring.", "Дорога между картами не бесплатна. В зависимости от сервера она стоит еды, воды и топлива, может занять время, а в пути может случиться всякое. Этот путеводитель расскажет, как проходит поездка и что взять с собой.");
		L.Add("Leaving and arriving", "Отъезд и прибытие");
		L.Add("Leaving zones sit at the edges of the map. Your map and the server's info show where they lead.", "Зоны выезда находятся по краям карты. Куда они ведут, видно на вашей карте и в информации о сервере.");
		L.Add("Step into one, alone, with your group on foot, or in a convoy of cars or boats. Everyone who enters the zone together travels together.", "Войдите в зону один, пешком с группой или колонной машин или лодок. Все, кто вошёл в зону вместе, едут вместе.");
		L.Add("A countdown starts. Walk or drive back out of the zone at any time to call the trip off.", "Начнётся обратный отсчёт. Чтобы отменить поездку, в любой момент покиньте зону, пешком или на машине.");
		L.Add("You arrive at the next server's arrival point. A car that comes along is parked at its car spot, and a convoy lines up behind it. For a few seconds after arriving you can't be hurt.", "Вы появитесь в точке прибытия следующего сервера. Машина, приехавшая с вами, встанет на своё место стоянки, а колонна выстроится за ней. Несколько секунд после прибытия вы неуязвимы.");
		L.Add("The ready-up table", "Таблица сбора");
		L.Add("Before you go: the ready-up table", "Перед отъездом: таблица сбора");
		L.Add("In the zone, everyone sees the same table: each person's health, food and water, the car's fuel (tanks and canisters both count) and, on long trips, whether you carry a spare wheel or a tyre repair kit. Red means short.", "В зоне все видят одну и ту же таблицу: здоровье, еду и воду каждого, топливо машины (считаются и бак, и канистры), а в долгих поездках - есть ли запасное колесо или ремкомплект шин. Красный цвет означает нехватку.");
		L.Add("The hub also works out your chance of surviving the trip, and each vehicle's chance of making it all the way.", "Хаб также рассчитывает ваш шанс пережить поездку и шанс каждой машины доехать до конца.");
		L.Add("Press Ready (R) or Not ready (N). Everyone has to be ready before the clock runs out, or nobody goes: leave the zone and come back to try again.", "Нажмите «Готов» (R) или «Не готов» (N). Все должны быть готовы до конца отсчёта, иначе никто не едет: выйдите из зоны и вернитесь, чтобы попробовать снова.");
		L.Add("Short of something? Some servers refuse the trip. Others let you ready up anyway, and then the road decides.", "Чего-то не хватает? Одни серверы не пустят в поездку. Другие всё равно разрешат сбор, и тогда решит дорога.");
		L.Add("Road events", "События в пути");
		L.Add("On the road: events", "В пути: события");
		L.Add("Once everyone is ready, the screen goes dark and the trip plays out as a film. You can't be hurt while it plays, and hunger and thirst stop.", "Когда все готовы, экран темнеет и поездка идёт как фильм. Пока он идёт, вы неуязвимы, а голод и жажда не растут.");
		L.Add("Along the way, events come up as cards: a river with the bridge out, a roadblock, a horde on the road, a fork, a boiling radiator, a deer or a lake, a stranger, a wounded survivor, a helicopter crash, mud, fever, nightfall, a blizzard, a gas zone.", "По пути события появляются в виде карточек: река с разрушенным мостом, блокпост, орда на дороге, развилка, закипевший радиатор, олень или озеро, незнакомец, раненый выживший, упавший вертолёт, грязь, лихорадка, ночь, метель, газовая зона.");
		L.Add("Each card has a few choices, and each choice shows a hint: safe, risky or dangerous. The exact odds stay hidden. What you carry changes them: the card shows which items help, and who has them.", "На каждой карточке несколько вариантов, и у каждого есть подсказка: безопасно, рискованно или опасно. Точные шансы скрыты. Их меняет то, что у вас с собой: карточка показывает, какие предметы помогут и у кого они есть.");
		L.Add("Some choices only appear when somebody carries the right thing, like Follow the compass or Patch the leak. Longer trips bring more cards.", "Некоторые варианты появляются, только если у кого-то есть нужная вещь, например «Идти по компасу» или «Заделать течь». Чем длиннее поездка, тем больше карточек.");
		L.Add("Voting and turning back", "Голосование и возврат");
		L.Add("Everyone votes on each card and can change their vote until they lock it in.", "Каждый голосует по каждой карточке и может менять голос, пока не закрепит его.");
		L.Add("- The choice with the most votes wins.", "- Побеждает вариант с наибольшим числом голосов.");
		L.Add("- A tie goes to the lead driver's pick.", "- При равенстве решает выбор ведущего водителя.");
		L.Add("- If nobody votes, the careful choice wins.", "- Если никто не голосует, побеждает осторожный вариант.");
		L.Add("Turn back (all of us) needs more than half of the party.", "Для «Повернуть назад (все)» нужно больше половины группы.");
		L.Add("Turn back alone can be pressed any time a card is up. A driver turns back with the car. Walking back on your own is riskier, and the further into the trip you are, the riskier it gets. When a driver turns back, each passenger chooses to go with them or stay with the convoy.", "«Вернуться одному» можно нажать в любой момент, пока открыта карточка. Водитель возвращается вместе с машиной. Идти назад в одиночку опаснее, и чем дальше вы в пути, тем выше риск. Когда водитель поворачивает назад, каждый пассажир решает: ехать с ним или остаться с колонной.");
		L.Add("Back at the zone you are as you are: anything used stays used, fuel burned is gone. Disconnecting during the trip counts as turning back.", "В зону вы вернётесь такими, какие есть: потраченное не вернётся, сожжённое топливо тоже. Отключение во время поездки считается возвратом.");
		L.Add("Time and delays", "Время и задержки");
		L.Add("Time, delays and costs", "Время, задержки и расходы");
		L.Add("Each server sets its own rules for trips that start there, from free and instant to real-world costs.", "Каждый сервер сам задаёт правила для поездок, которые начинаются на нём: от бесплатных и мгновенных до реальных затрат.");
		L.Add("Costs are counted per 10 km of the trip: food, water and fuel. A full DayZ stomach bar is about 5000 kcal; a can of beans is 800 kcal and a water bottle 1 L.", "Расходы считаются на каждые 10 км пути: еда, вода и топливо. Полная шкала сытости в DayZ - около 5000 ккал; банка фасоли - 800 ккал, бутылка воды - 1 л.");
		L.Add("On servers with travel time you are on the road until you arrive, and you can't log in anywhere else meanwhile.", "На серверах со временем в пути вы находитесь в дороге до прибытия и пока не можете зайти ни на какой другой сервер.");
		L.Add("Events can add to it. A wrong turn adds kilometres and time. Waiting out a horde, resting a fever or making camp for the night all take hours. Some choices save time instead: a compass shortcut, or the survivor you helped telling you a quicker way.", "События могут его увеличить. Неверный поворот добавляет километры и время. Переждать орду, отлежаться с лихорадкой или встать лагерем на ночь - всё это занимает часы. Некоторые решения, наоборот, экономят время: срезка по компасу или короткий путь, который подскажет спасённый вами выживший.");
		L.Add("If the car is lost on the way, the rest of the trip is on foot, at walking speed.", "Если машина потеряна в пути, остаток дороги придётся пройти пешком, с пешей скоростью.");
		L.Add("On instant-arrival servers there is no clock, so choices that would cost time carry more risk instead.", "На серверах с мгновенным прибытием времени в пути нет, поэтому решения, которые стоили бы времени, несут больше риска.");
		L.Add("What can go wrong", "Что может пойти не так");
		L.Add("The road can wound you, take some of your gear, take the car, or kill you.", "Дорога может ранить вас, отнять часть снаряжения, машину или жизнь.");
		L.Add("A death on the road is a real death. You respawn fresh on the starting server, and your gear is lost: it does not go to the rest of your group.", "Смерть в пути - настоящая смерть. Вы возродитесь новым персонажем на стартовом сервере, а снаряжение пропадёт: остальной группе оно не достанется.");
		L.Add("Eating raw meat or fish can make you sick, and a sick member slows the party down. A bandage, rags or a first aid kit turns a deadly wound into a bad one.", "От сырого мяса или рыбы можно заболеть, а больной замедляет всю группу. Бинт, тряпки или аптечка превращают смертельную рану в тяжёлую.");
		L.Add("At the end everyone sees a summary: how long it took, who was hurt, and what was lost.", "В конце все видят итог: сколько заняла дорога, кто пострадал и что потеряно.");
		L.Add("Read the survival chance on the ready-up table. If it is low, top up first: eat, drink, fill the tank, heal up.", "Смотрите шанс выжить в таблице сбора. Если он низкий, сначала подготовьтесь: поешьте, попейте, заправьте бак, подлечитесь.");
		L.Add("Pack: the basics", "С собой: основное");
		L.Add("Packing list: the basics", "Что взять: основное");
		L.Add("The ready-up table checks these first. The trip is refused, or gets dangerous, without them.", "Таблица сбора проверяет это в первую очередь. Без этого в поездку не пустят или она станет опасной.");
		L.Add("Food", "Еда");
		L.Add("Every 10 km costs food. The ready-up table shows what you have and what you need. Closed cans need an opener or a knife.", "Каждые 10 км стоят еды. Таблица сбора показывает, сколько у вас есть и сколько нужно. Для закрытых банок нужна открывалка или нож.");
		L.Add("Water", "Вода");
		L.Add("Every 10 km costs water too. Fill bottles and canteens before you leave.", "Каждые 10 км стоят и воды. Наполните бутылки и фляги перед отъездом.");
		L.Add("Fuel", "Топливо");
		L.Add("Cars and boats burn fuel per 10 km. Full jerry cans in the car count for the trip as well as the tank.", "Машины и лодки тратят топливо на каждые 10 км. Полные канистры в машине учитываются наравне с баком.");
		L.Add("Tyre repair kit", "Ремкомплект шин");
		L.Add("Long trips need a spare wheel of your car's type or a tyre repair kit, for flats on the way.", "В долгих поездках нужно запасное колесо для вашей машины или ремкомплект шин - на случай прокола.");
		L.Add("Bandages", "Бинты");
		L.Add("A bandage, rags or a first aid kit turns a deadly wound on the road into a bad one. Patch up a wounded survivor and they may know a shortcut.", "Бинт, тряпки или аптечка превращают смертельную рану в пути в тяжёлую. Перевяжите раненого выжившего - возможно, он знает короткий путь.");
		L.Add("Knife", "Нож");
		L.Add("Opens cans, and you'll want one for whatever you hunt or catch on the way.", "Открывает банки и пригодится для всего, что вы добудете или поймаете в пути.");
		L.Add("Pack: the road", "С собой: дорога");
		L.Add("Packing list: the road", "Что взять: в дорогу");
		L.Add("Tools that open better choices on the road cards.", "Инструменты, которые открывают лучшие варианты на карточках в пути.");
		L.Add("Compass", "Компас");
		L.Add("At a fork, Follow the compass always finds the right way. It also helps if you push on through a blizzard.", "На развилке «Идти по компасу» всегда выводит на верный путь. Он помогает и если идти напролом через метель.");
		L.Add("Does the same job as a compass: the sure way at a fork, and safer going in a blizzard.", "Делает то же, что компас: верный путь на развилке и безопаснее в метель.");
		L.Add("Rope", "Верёвка");
		L.Add("A safer river crossing, by car or on foot, and a tow out of the mud from a second car.", "Безопаснее переправа через реку, на машине или пешком, и буксир из грязи второй машиной.");
		L.Add("Epoxy putty", "Эпоксидная замазка");
		L.Add("A boiling radiator: Patch the leak works with this or duct tape, and the car is good as new.", "Закипел радиатор: «Заделать течь» работает с ней или с изолентой, и машина как новая.");
		L.Add("Duct tape", "Изолента");
		L.Add("Patches a leaking radiator just like epoxy putty does.", "Заделывает течь в радиаторе так же, как эпоксидная замазка.");
		L.Add("Shovel", "Лопата");
		L.Add("Stuck to the axles: a shovel, field shovel or farming hoe digs the car out.", "Застряли по самые оси: лопата, сапёрная лопата или мотыга откопает машину.");
		L.Add("Pack: food on the way", "С собой: еда в пути");
		L.Add("Packing list: food on the way", "Что взять: еда в пути");
		L.Add("Hunting and fishing on the road feed the whole party, if you can cook what you catch.", "Охота и рыбалка в пути кормят всю группу, если есть на чём приготовить добычу.");
		L.Add("A rifle", "Винтовка");
		L.Add("A deer only shows up if someone has a rifle. Rifles also make a fight at a roadblock or a look at a heli crash safer. Any gun lets you fight or rob.", "Олень появится, только если у кого-то есть винтовка. С винтовкой безопаснее бой на блокпосту и осмотр упавшего вертолёта. Любое оружие позволяет драться или грабить.");
		L.Add("Fishing rod", "Удочка");
		L.Add("Fish at a lake, safer but slower than hunting. Hooks work too.", "Рыбалка на озере: безопаснее охоты, но дольше. Подойдут и крючки.");
	}

	// the guide's last pages, the restart helper, the language picker
	protected static void Fill2(DL_Lang L)
	{
		L.Add("Matches", "Спички");
		L.Add("Cook the meat and fish, or eat them raw and risk getting sick. A fire also makes camp at night or shelter in a blizzard safer.", "Приготовьте мясо и рыбу или ешьте сырыми с риском заболеть. Костёр также делает безопаснее ночлег и укрытие в метель.");
		L.Add("Lighter", "Зажигалка");
		L.Add("Starts a fire just like matches do. So does a hand drill kit.", "Разжигает огонь так же, как спички. Подойдёт и набор для добычи огня трением.");
		L.Add("Canteen", "Фляга");
		L.Add("Water for you, and for the radiator: let it cool, then top it up.", "Вода для вас и для радиатора: дайте ему остыть, потом долейте.");
		L.Add("Headtorch", "Налобный фонарь");
		L.Add("Keep going after dark with a headtorch, flashlight or spotlight. It's safer than going without.", "Продолжайте путь в темноте с налобным фонарём, фонариком или прожектором. Так безопаснее, чем без света.");
		L.Add("Pack: trouble", "С собой: беда");
		L.Add("Packing list: when it goes wrong", "Что взять: на крайний случай");
		L.Add("Things you hope not to need.", "То, что, надеемся, не понадобится.");
		L.Add("Charcoal tablets", "Активированный уголь");
		L.Add("Fever on the road: give medicine instead of resting a day or pushing on sick. Tetracycline and painkillers work too.", "Лихорадка в пути: дайте лекарство, вместо того чтобы отлёживаться день или идти больным. Подойдут и тетрациклин, и обезболивающее.");
		L.Add("Tetracycline", "Тетрациклин");
		L.Add("Medicine for a fever on the way, the strongest choice against it.", "Лекарство от лихорадки в пути, самое сильное средство против неё.");
		L.Add("Gas mask", "Противогаз");
		L.Add("A toxic zone across the road: masks on and straight through, with no detour.", "Токсичная зона на дороге: противогазы надеть и прямо насквозь, без объезда.");
		L.Add("Heat pack", "Грелка");
		L.Add("In a blizzard, shelter and wait is safer with a fire or a heat pack.", "В метель укрыться и переждать безопаснее с костром или грелкой.");
		L.Add("First aid kit", "Аптечка");
		L.Add("Counts as a bandage: patch a survivor, and it makes a deadly wound on the road a bad one.", "Считается бинтом: перевяжите выжившего, а смертельная рана в пути станет тяжёлой.");
		L.Add("Flashlight", "Фонарик");
		L.Add("Lights the way at night if you have no headtorch.", "Освещает путь ночью, если нет налобного фонаря.");
		L.Add("Tips", "Советы");
		L.Add("Tips for a good trip", "Советы для удачной поездки");
		L.Add("- Check the ready-up table before you press Ready. Red rows and a low survival chance mean top up first.", "- Проверьте таблицу сбора, прежде чем нажать «Готов». Красные строки и низкий шанс выжить - сначала пополните запасы.");
		L.Add("- Travel as a group. More people means more hands for the cards, more gear between you, and someone to carry what you forgot.", "- Путешествуйте группой. Больше людей - больше рук для карточек, больше снаряжения на всех и кто-то, у кого есть забытое вами.");
		L.Add("- Spread the useful items around the group. The card shows who has what, and anyone's item counts.", "- Распределите полезные вещи по группе. Карточка показывает, у кого что есть, и засчитывается вещь любого.");
		L.Add("- Fill up before the zone: a full tank plus a jerry can, food and water for everyone.", "- Запаситесь до зоны: полный бак плюс канистра, еда и вода на всех.");
		L.Add("- Bring a compass, rope and something to make fire. They come up again and again.", "- Возьмите компас, верёвку и чем развести огонь. Они нужны снова и снова.");
		L.Add("- When in doubt, the careful choice is usually slower but safer. Time lost on the road is better than a life.", "- Если сомневаетесь, осторожный вариант обычно медленнее, но безопаснее. Лучше потерять время в пути, чем жизнь.");
		L.Add("- Walking back out of the zone, or turning back alone, is always an option.", "- Выйти из зоны или вернуться одному можно всегда.");
		// DriveLinkRestart: the one-time helper setup (tray_setup.layout, dt_setupmenu.c)
		L.Add("DriveLink helper: one-time setup", "Помощник DriveLink: разовая настройка");
		L.Add("Setup completed - check again", "Настройка завершена - проверить снова");
		L.Add("Cancel travel", "Отменить поездку");
		L.Add("DriveLink needs to restart DayZ for this route. Temporary GOD MODE protects you during this setup wait.", "Для этого маршрута DriveLink нужно перезапустить DayZ. Пока вы ждёте настройки, вас защищает временный РЕЖИМ БОГА.");
		L.Add("Find this mod's folder and run Helper > DriveLink Setup.exe. The vanilla launcher's Open folder option may not work. Browse manually: your Steam library > steamapps > workshop > content > 221100 > 3824238331 > Helper > DriveLink Setup.exe. Workshop mod ID: 3824238331.", "Найдите папку этого мода и запустите Helper > DriveLink Setup.exe. Пункт «Открыть папку» в стандартном лаунчере может не работать. Откройте вручную: ваша библиотека Steam > steamapps > workshop > content > 221100 > 3824238331 > Helper > DriveLink Setup.exe. ID мода в Мастерской: 3824238331.");
		L.Add("If you installed a local test copy, use the mod folder you added to the launcher instead.", "Если вы установили локальную тестовую копию, используйте папку мода, которую добавили в лаунчер.");
		L.Add("Finish setup and return here; readiness is detected automatically. Cancel to stay. Temporary protection ends when travel resumes, you cancel, leave the zone, or the three-minute wait expires.", "Завершите настройку и вернитесь сюда: готовность определится автоматически. Нажмите «Отменить», чтобы остаться. Временная защита заканчивается, когда поездка продолжится, вы отмените её, покинете зону или истекут три минуты ожидания.");
		// the countdown notification (DL_ClientHud)
		L.Add("Leaving in {n} s. Step out of the zone to cancel.", "Отправление через {n} с. Выйдите из зоны, чтобы отменить.");
		L.Add("Trip: {price}.", "Поездка: {price}.");
		L.Add("Travel cancelled.", "Поездка отменена.");
		// the main menu's road banner (DL_MainMenu); the durations come from DL_TravelCost.Duration
		L.Add("On the road to {target}: about {time} left", "В пути на {target}: осталось около {time}");
		L.Add("You have arrived: join {target}", "Вы прибыли: зайдите на {target}");
		L.Add("{h} h {m} min", "{h} ч {m} мин");
		L.Add("{n} min", "{n} мин");
		// units used inside other texts (DL_TravelCost.Kcal / Ml, the film's km)
		L.Add("{n} kcal", "{n} ккал");
		L.Add("{n} ml", "{n} мл");
		L.Add("{n} L", "{n} л");
		L.Add("{n} km", "{n} км");
		// the loading film between servers (DL_TransitionFilm)
		L.Add("Travelling to {target} - {phase}", "Путешествие на {target} - {phase}");
		L.Add("connecting", "подключение");
		L.Add("server login: {n} s (Esc to cancel)", "вход на сервер: {n} с (Esc - отмена)");
		L.Add("loading destination", "загрузка места назначения");
		L.Add("changing servers", "смена сервера");
		L.Add("preparing arrival", "подготовка к прибытию");
		// "not enough supplies" (DL_ShortMenu)
		L.Add("Not enough supplies for {zone}", "Не хватает припасов: {zone}");
		L.Add("Your chance of surviving the trip: unknown (no answer from the hub)", "Ваш шанс пережить поездку: неизвестен (хаб не ответил)");
		L.Add("Your chance of surviving the trip: {pct}%", "Ваш шанс пережить поездку: {pct}%");
		L.Add("{vehicle} makes it all the way: unknown", "{vehicle} доедет до конца: шанс неизвестен");
		L.Add("{vehicle} makes it all the way: {pct}%", "{vehicle} доедет до конца: {pct}%");
		L.Add("Trip: {price}", "Поездка: {price}");
		L.Add("You have", "У вас есть");
		L.Add("The trip needs", "Нужно в пути");
		L.Add("You", "Вы");
		L.Add("health", "здоровье");
		L.Add("food", "еда");
		L.Add("water", "вода");
		L.Add("{name}: health (chance {pct}%)", "{name}: здоровье (шанс {pct}%)");
		L.Add("{name}: health", "{name}: здоровье");
		L.Add("{name}: food", "{name}: еда");
		L.Add("{name}: water", "{name}: вода");
		L.Add("{vehicle}: fuel (tank + canisters)", "{vehicle}: топливо (бак + канистры)");
		L.Add("spare wheel or tyre repair kit", "запасное колесо или ремкомплект шин");
		L.Add("yes", "да");
		L.Add("no", "нет");
		L.Add("{leader} leads this trip. {tail}", "{leader} ведёт эту поездку. {tail}");
		L.Add("{leader} leads this trip. ", "{leader} ведёт эту поездку. ");
		L.Add("[Y] Travel anyway", "[Y] Всё равно ехать");
		L.Add("[N] Don't go", "[N] Не ехать");
		L.Add("[N] OK", "[N] ОК");
		L.Add("You keep control of your vehicle while this is open.", "Пока окно открыто, вы управляете своей машиной.");
	}

	// the road film (DL_FilmPlayer): skip line and captions. "You ..." keys are the solo trip's exact lines, so the
	// verb fits; the "{who} ..." ones avoid a gendered past tense where they can.
	protected static void Fill3(DL_Lang L)
	{
		L.Add("Space: vote to skip (everyone has to)", "Пробел: голос за пропуск (нужны все)");
		L.Add("Space: skip", "Пробел: пропустить");
		L.Add("You voted to skip - waiting for the others", "Вы проголосовали за пропуск - ждём остальных");
		L.Add("You voted. Skip: {votes} of {total} - everyone has to press Space", "Ваш голос учтён. Пропуск: {votes} из {total} - Пробел должны нажать все");
		L.Add("Skip: {votes} of {total} - everyone has to press Space", "Пропуск: {votes} из {total} - Пробел должны нажать все");
		L.Add("The convoy rolls on: {km}", "Колонна едет дальше: {km}");
		L.Add("The formation flies on: {km}", "Строй летит дальше: {km}");
		L.Add("In the air: {km}", "В воздухе: {km}");
		L.Add("On the road: {km}", "В пути: {km}");
		L.Add("The boats keep to swimming pace: {km}", "Лодки идут со скоростью пловцов: {km}");
		L.Add("Swimming: {km}", "Вплавь: {km}");
		L.Add("The convoy keeps to walking pace: {km}", "Колонна идёт со скоростью пешеходов: {km}");
		L.Add("On foot: {km}", "Пешком: {km}");
		L.Add("Blew a tyre. {donor}'s spare fits: {who} puts it on.", "Пробито колесо. Запаска {donor} подходит: {who} ставит её.");
		L.Add("Blew a tyre. You put on the spare.", "Пробито колесо. Вы поставили запаску.");
		L.Add("Blew a tyre. {who} put on the spare.", "Пробито колесо. {who} ставит запаску.");
		L.Add("Blew a tyre. You patched it.", "Пробито колесо. Вы его заклеили.");
		L.Add("Blew a tyre. {who} patched it.", "Пробито колесо. {who} заклеивает его.");
		L.Add("The engine is giving out. You patches it up with the blowtorch.", "Двигатель сдаёт. Вы латаете его паяльной лампой.");
		L.Add("The engine is giving out. {who} patches it up with the blowtorch.", "Двигатель сдаёт. {who} латает его паяльной лампой.");
		L.Add("The engine gave out - no blowtorch. The car stays here.", "Двигатель отказал, паяльной лампы нет. Машина остаётся здесь.");
		L.Add("Blew a tyre - no spare. The car stays here.", "Пробито колесо, запаски нет. Машина остаётся здесь.");
		L.Add("Out of gas. You found some fuel!", "Бензин кончился. Вы нашли немного топлива!");
		L.Add("Out of gas. {who} found some fuel!", "Бензин кончился. {who} находит немного топлива!");
		L.Add("Running dry. {who} brings a jerry can.", "Бак почти пуст. {who} несёт канистру.");
		L.Add("Out of fuel: an emergency landing.", "Топливо кончилось: аварийная посадка.");
		L.Add("Out of gas. Nothing found: the boat is left to drift.", "Бензин кончился. Ничего не найдено: лодку бросают дрейфовать.");
		L.Add("Out of gas. Nothing found: over the side, swimming from here.", "Бензин кончился. Ничего не найдено: за борт, дальше вплавь.");
		L.Add("Out of gas. Nothing found: the car stays here.", "Бензин кончился. Ничего не найдено: машина остаётся здесь.");
		L.Add("Out of gas. Nothing found: on foot from here.", "Бензин кончился. Ничего не найдено: дальше пешком.");
		L.Add("{n} fuel docks along the way: every tank and can filled.", "Лодочных заправок по пути: {n}. Все баки и канистры полны.");
		L.Add("{n} working gas stations along the way: every tank and can filled.", "Работающих заправок по пути: {n}. Все баки и канистры полны.");
		L.Add("Rain, {n} times: everyone drinks, every bottle filled.", "Дождь, раз: {n}. Все пьют, все бутылки полны.");
		L.Add("{n} wells along the way: everyone drinks, every bottle filled.", "Колодцев по пути: {n}. Все пьют, все бутылки полны.");
		L.Add("Food found along the way, {n} times.", "Еду находили по пути, раз: {n}.");
		L.Add("A fuel dock! Every tank and can filled.", "Лодочная заправка! Все баки и канистры полны.");
		L.Add("A working gas station! Every tank and can filled.", "Работающая заправка! Все баки и канистры полны.");
		L.Add("Rain! Everyone drinks, every bottle filled.", "Дождь! Все пьют, все бутылки полны.");
		L.Add("A well! Everyone drinks, every bottle filled.", "Колодец! Все пьют, все бутылки полны.");
		L.Add("You found food for the road.", "Вы нашли еду в дорогу.");
		L.Add("{who} found food for the road.", "{who} находит еду в дорогу.");
		L.Add("You swims on beside the boats: no seat left.", "Вы плывёте рядом с лодками: мест нет.");
		L.Add("{who} swims on beside the boats: no seat left.", "{who} плывёт рядом с лодками: мест нет.");
		L.Add("You drowned.", "Вы утонули.");
		L.Add("{who} drowned.", "{who} утонул(а).");
		L.Add("You walks on: no seat left.", "Вы идёте пешком: мест нет.");
		L.Add("{who} walks on: no seat left.", "{who} идёт пешком: мест нет.");
		L.Add("You climbs into another car.", "Вы пересаживаетесь в другую машину.");
		L.Add("{who} climbs into another car.", "{who} пересаживается в другую машину.");
		L.Add("You didn't survive the attack.", "Вы не пережили нападение.");
		L.Add("{who} didn't survive the attack.", "{who} не пережил(а) нападение.");
		L.Add("Infected! You fought it off.", "Заражённые! Вы отбились.");
		L.Add("Infected! {who} fought it off.", "Заражённые! {who} отбивается.");
		L.Add("Food and water ran low: everyone rations.", "Еда и вода на исходе: все экономят.");
		L.Add("You didn't make it.", "Вы не выжили.");
		L.Add("{who} didn't make it.", "{who} не выжил(а).");
	}
}
