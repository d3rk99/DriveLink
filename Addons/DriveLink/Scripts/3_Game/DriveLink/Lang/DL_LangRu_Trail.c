// DriveLink Russian texts: trail (event cards, ready-up, votes). Keys are the English text as shown.
class DL_LangRu_Trail
{
	static void Fill(DL_Lang L)
	{
		Fill1(L);
		Fill2(L);
		Fill3(L);
	}

	// the default deck (DL_Trail.c): cards, options, outcomes
	protected static void Fill1(DL_Lang L)
	{
		L.Add("River crossing", "Переправа");
		L.Add("The bridge is gone. The river runs fast and brown.", "Моста больше нет. Река бурая и быстрая.");
		L.Add("Ford it", "Переехать вброд");
		L.Add("Across. Wet boots, nothing lost.", "На том берегу. Ботинки мокрые, но всё на месте.");
		L.Add("The current takes a bag: {who} loses some gear.", "Течение уносит сумку: {who} лишается части снаряжения.");
		L.Add("The water floods the engine. The car stays in the river.", "Вода заливает двигатель. Машина остаётся в реке.");
		L.Add("Look for another bridge", "Искать другой мост");
		L.Add("Found one upstream, two hours out of the way.", "Мост нашёлся выше по течению: два часа крюка.");
		L.Add("Wade across on foot", "Перейти вброд пешком");
		L.Add("Across, soaked and cold.", "Вы на том берегу: промокли и замёрзли.");
		L.Add("{who} slips and is dragged under, then pulled out half drowned.", "{who} поскальзывается и уходит под воду. Вытащить удаётся еле-еле.");
		L.Add("{who} is swept away.", "{who}: унесло течением.");
		L.Add("Roadblock", "Блокпост");
		L.Add("Cars across the road, rifles behind them. \"Toll road, friends.\"", "Машины поперёк дороги, за ними винтовки. «Дорога платная, друзья».");
		L.Add("Pay the toll", "Заплатить за проезд");
		L.Add("They take their share and wave you through.", "Они забирают свою долю и машут: проезжайте.");
		L.Add("Fight through", "Прорваться с боем");
		L.Add("A short fight. They scatter.", "Короткая стычка. Они разбегаются.");
		L.Add("Through, but {who} is hit.", "Прорвались, но {who} получает пулю.");
		L.Add("{who} doesn't make it through the fight.", "{who} не переживает этот бой.");
		L.Add("Turn off and go around", "Свернуть и объехать");
		L.Add("Back roads: an hour longer, more fuel burnt.", "Просёлки: на час дольше и больше топлива.");
		L.Add("Horde on the road", "Орда на дороге");
		L.Add("Infected, dozens of them, shuffling down the road ahead.", "Заражённые, десятки, бредут по дороге впереди.");
		L.Add("Plow through", "Проехать напролом");
		L.Add("Bodies on the bonnet, but through.", "Тела на капоте, но прорвались.");
		L.Add("The radiator is crushed. The car dies a kilometre on.", "Радиатор смят. Через километр машина глохнет.");
		L.Add("Sneak around them", "Тихо обойти их");
		L.Add("Slow and quiet through the trees. Nobody saw you.", "Медленно и тихо через лес. Вас никто не заметил.");
		L.Add("One of them turns. {who} is bitten.", "Один из них оборачивается. {who} получает укус.");
		L.Add("Wait for them to pass", "Переждать, пока пройдут");
		L.Add("Three hours in a ditch. They pass.", "Три часа в канаве. Они проходят мимо.");
		L.Add("Fork in the road", "Развилка");
		L.Add("The signs are rusted blank. Left or right?", "Указатели проржавели насквозь. Налево или направо?");
		L.Add("Left", "Налево");
		L.Add("Right", "Направо");
		L.Add("The right way.", "Верный путь.");
		L.Add("Wrong way. It takes a while to notice.", "Не туда. Заметили не сразу.");
		L.Add("Wrong way. Back the way you came.", "Не туда. Приходится возвращаться.");
		L.Add("Follow the compass", "Идти по компасу");
		L.Add("{item} points the way. A shortcut, even.", "{item} указывает путь. Даже срезали.");
		L.Add("Radiator boiling", "Радиатор кипит");
		L.Add("Steam pours from under the bonnet. The needle is in the red.", "Из-под капота валит пар. Стрелка в красной зоне.");
		L.Add("Patch the leak", "Заделать течь");
		L.Add("{who} patches it with {item}. Good as new.", "{who} заделывает течь ({item}). Как новенький.");
		L.Add("Let it cool, top it up", "Дать остыть и долить");
		L.Add("An hour by the road, then on.", "Час у обочины, и дальше в путь.");
		L.Add("Nothing to top it up with. It cracks. The car stays.", "Долить нечем. Радиатор лопается. Машина остаётся.");
		L.Add("Push on", "Продолжать путь");
		L.Add("It holds. Somehow.", "Держится. Каким-то чудом.");
		L.Add("The engine seizes. The car stays here.", "Двигатель заклинивает. Машина остаётся здесь.");
		L.Add("Deer in the field", "Олень в поле");
		L.Add("A deer, grazing a hundred metres off the road.", "Олень пасётся в сотне метров от дороги.");
		L.Add("Hunt it", "Поохотиться");
		L.Add("A clean shot, cooked over a fire. Meat for everyone.", "Чистый выстрел, мясо жарится на костре. Хватит на всех.");
		L.Add("A clean shot, but nothing to make a fire with. Raw meat: {who} gets sick.", "Чистый выстрел, но развести костёр нечем. Сырое мясо: {who} заболевает.");
		L.Add("Missed. It's gone.", "Промах. Олень ушёл.");
		L.Add("Keep going", "Двигаться дальше");
		L.Add("It watches you go.", "Он провожает вас взглядом.");
		L.Add("A quiet lake", "Тихое озеро");
		L.Add("A lake by the road, flat and grey. Fish jump now and then.", "Озеро у дороги, гладкое и серое. Время от времени плещется рыба.");
		L.Add("Fish", "Порыбачить");
		L.Add("A good catch, cooked on the shore.", "Хороший улов, приготовленный на берегу.");
		L.Add("A good catch, eaten raw. {who} gets sick.", "Хороший улов, но съеден сырым. {who} заболевает.");
		L.Add("Fill the bottles", "Наполнить бутылки");
		L.Add("Everyone drinks.", "Все напились.");
		L.Add("On you go.", "Путь продолжается.");
		L.Add("A stranger", "Незнакомец");
		L.Add("A man by the road, hands up. \"Room for one more? I know these roads.\"", "Мужчина у дороги, руки подняты. «Найдётся место ещё для одного? Я знаю эти дороги».");
		L.Add("Take him along", "Взять с собой");
		L.Add("He knows a shortcut.", "Он знает короткую дорогу.");
		L.Add("He eats a lot and says little.", "Ест много, говорит мало.");
		L.Add("Gone in the night, and some of your gear with him.", "Ночью он исчез, а с ним и часть вашего снаряжения.");
		L.Add("Leave him", "Оставить его");
		L.Add("He watches you go.", "Он провожает вас взглядом.");
		L.Add("Rob him", "Ограбить его");
		L.Add("He has some food. You take it.", "У него есть еда. Вы её забираете.");
		L.Add("He was armed. {who} is shot.", "Он был вооружён. {who} получает пулю.");
		L.Add("Wounded survivor", "Раненая выжившая");
		L.Add("A woman sits against a car, bleeding through her jacket.", "Женщина сидит, прислонившись к машине. Куртка пропитана кровью.");
		L.Add("Patch her up", "Перевязать её");
		L.Add("{who} uses {item} on her. She tells you a safe road: you save time.", "{who} оказывает ей помощь ({item}). Она подсказывает безопасную дорогу: вы экономите время.");
		L.Add("Leave her", "Оставить её");
		L.Add("You don't look back.", "Вы не оглядываетесь.");
		L.Add("Smoke on the horizon", "Дым на горизонте");
		L.Add("A black column of smoke: a helicopter came down not far off the road.", "Чёрный столб дыма: недалеко от дороги упал вертолёт.");
		L.Add("Investigate", "Осмотреть");
		L.Add("Military rations in the wreck.", "В обломках армейские пайки.");
		L.Add("Infected all around it. {who} is bitten getting away.", "Вокруг полно заражённых. При отходе {who} получает укус.");
		L.Add("{who} doesn't come back from the wreck.", "{who} не возвращается от обломков.");
		L.Add("Keep your distance", "Держаться подальше");
		L.Add("Not worth it.", "Оно того не стоит.");
		L.Add("Stuck", "Застряли");
		L.Add("The wheels spin. The car is sunk to the axles.", "Колёса буксуют. Машина села по самые мосты.");
		L.Add("Dig it out", "Откопать");
		L.Add("{who} digs with {item}. Out in half an hour.", "{who} откапывает машину ({item}). Через полчаса выбрались.");
		L.Add("Tow it with another car", "Вытащить другой машиной");
		L.Add("The rope holds. Out.", "Трос выдержал. Выбрались.");
		L.Add("Push", "Толкать");
	}

	// the rest of the deck, then the vote card (DL_Trail.c, DL_TrailView.c)
	protected static void Fill2(DL_Lang L)
	{
		L.Add("Everyone pushes. Out after two hours.", "Толкают все. Через два часа выбрались.");
		L.Add("It won't move. The car stays.", "Ни с места. Машина остаётся.");
		L.Add("Fever", "Лихорадка");
		L.Add("{who} is shivering and pale. Food poisoning, maybe worse.", "{who}: озноб и бледность. Отравление, а может, что похуже.");
		L.Add("Rest a day", "Отдохнуть день");
		L.Add("A day lost. The fever breaks.", "День потерян. Жар спадает.");
		L.Add("Give medicine", "Дать лекарство");
		L.Add("{item} does it.", "{item} помогает.");
		L.Add("They hold on.", "Обошлось.");
		L.Add("{who} gets worse.", "{who}: состояние ухудшается.");
		L.Add("{who} doesn't wake up.", "{who} не просыпается.");
		L.Add("Night falls", "Наступает ночь");
		L.Add("It's getting dark fast.", "Быстро темнеет.");
		L.Add("A long night, but on schedule.", "Долгая ночь, но без опозданий.");
		L.Add("In the dark you miss a turn.", "В темноте вы пропускаете поворот.");
		L.Add("Something in the dark. {who} is hurt.", "Что-то в темноте. {who} получает рану.");
		L.Add("Make camp", "Разбить лагерь");
		L.Add("A fire, some sleep. On at first light.", "Костёр, немного сна. С рассветом снова в путь.");
		L.Add("No fire. A cold night: {who} is sick in the morning.", "Без костра. Холодная ночь: к утру {who} заболевает.");
		L.Add("Blizzard", "Метель");
		L.Add("The snow comes sideways. You can't see the road.", "Снег летит стеной. Дороги не видно.");
		L.Add("Shelter and wait", "Укрыться и переждать");
		L.Add("It blows over by morning.", "К утру стихает.");
		L.Add("No fire: {who} gets frostbite.", "Без костра: {who} получает обморожение.");
		L.Add("Through it.", "Прорвались.");
		L.Add("Lost in the white.", "Заблудились в белой мгле.");
		L.Add("{who} is lost in the snow.", "{who} пропадает в снегу.");
		L.Add("Gas zone", "Газовая зона");
		L.Add("Yellow haze over the road ahead. The birds are all dead.", "Жёлтая дымка над дорогой впереди. Все птицы мертвы.");
		L.Add("Masks on, straight through", "Надеть противогазы и напрямик");
		L.Add("Through the haze, breathing hard.", "Сквозь дымку, тяжело дыша.");
		L.Add("Go around", "Обойти стороной");
		L.Add("A long detour.", "Долгий крюк.");
		L.Add("Hold your breath and run", "Задержать дыхание и рвануть");
		L.Add("Coughing, but through.", "С кашлем, но прорвались.");
		L.Add("{who} breathed too much of it.", "{who}: слишком много газа в лёгких.");
		// what an outcome adds (DL_TrailGame.Resolve), the trail's line in the journey story
		L.Add("{who} was badly hurt, but {by}'s {item} kept them alive.", "{who}: тяжёлое ранение, но благодаря предмету «{item}» ({by}) удалось выжить.");
		L.Add("{who} was badly hurt, but {item} kept them alive.", "{who}: тяжёлое ранение, но благодаря предмету «{item}» удалось выжить.");
		L.Add("The party turns back.", "Группа поворачивает назад.");
		L.Add("{title}: {label}. {text}", "{title}: {label}. {text}");
		// the vote card
		L.Add("safe", "безопасно");
		L.Add("risky", "рискованно");
		L.Add("dangerous", "опасно");
		L.Add("On the road: choice {n} of {of}", "В пути: выбор {n} из {of}");
		L.Add("On the road: choice {n}", "В пути: выбор {n}");
		L.Add("On the road: your choice", "В пути: ваш выбор");
		L.Add("Turn back (all of us)", "Повернуть назад (все)");
		L.Add("[{n}] {label}", "[{n}] {label}");
		L.Add("needs more than half", "нужно больше половины");
		L.Add("with {help}", "С собой: {help}");
		L.Add("{item} (a trunk)", "{item} (в багажнике)");
		L.Add("Click your answer (or press its number).", "Нажмите на ответ (или его цифру).");
		L.Add("[L] Lock in my vote", "[L] Закрепить голос");
		L.Add("[T] Turn back alone", "[T] Вернуться одному");
		L.Add("Sure? You go back on your own", "Точно? Вы вернётесь в одиночку");
		L.Add("Only the driver can turn the car back", "Развернуть машину может только водитель");
		L.Add("You are watching: the party decides.", "Вы наблюдаете: решает группа.");
		L.Add("You", "Вы");
		L.Add("You*", "Вы*");
		L.Add("{n} s", "{n} с");
		L.Add("{n} of {m} voted", "Проголосовали: {n} из {m}");
		L.Add("{n} of {m} voted, {k} locked in (*)", "Проголосовали: {n} из {m}, закрепили: {k} (*)");
		L.Add("{n} of {m} voted. You locked in.", "Проголосовали: {n} из {m}. Ваш голос закреплён.");
		L.Add("{n} of {m} voted, {k} locked in (*). You locked in.", "Проголосовали: {n} из {m}, закрепили: {k} (*). Ваш голос закреплён.");
		L.Add("{n} of {m} voted. Click a choice (or press its number).", "Проголосовали: {n} из {m}. Выберите вариант (или нажмите его цифру).");
		L.Add("{n} of {m} voted, {k} locked in (*). Click a choice (or press its number).", "Проголосовали: {n} из {m}, закрепили: {k} (*). Выберите вариант (или нажмите его цифру).");
	}

	// the summary and the ready-up table (DL_Trail.c, DL_TrailClient.c)
	protected static void Fill3(DL_Lang L)
	{
		// the summary
		L.Add("You turned back", "Вы повернули назад");
		L.Add("Nobody made it", "Не выжил никто");
		L.Add("You made it", "Вы добрались");
		L.Add("Time on the road: {t}", "Время в пути: {t}");
		L.Add("Delays: +{t}", "Задержки: +{t}");
		L.Add("Shortcuts: -{t}", "Срезали: -{t}");
		L.Add("Detours: {n} km", "Объезды: {n} км");
		L.Add("{h} h {m} min", "{h} ч {m} мин");
		L.Add("{n} h", "{n} ч");
		L.Add("{n} min", "{n} мин");
		L.Add("{who} died on the road.", "{who}: гибель в пути.");
		L.Add("{who} turned back alone.", "{who}: возвращение в одиночку.");
		L.Add("{who} is badly hurt.", "{who}: тяжёлое ранение.");
		L.Add("{who} is hurt.", "{who}: ранение.");
		L.Add("{who} is sick.", "{who}: болезнь.");
		L.Add("Lost: {car}.", "Потеряно: {car}.");
		// the ready-up table
		L.Add("Travel to {to}?", "Ехать: {to}?");
		L.Add("Trip: {price}", "Поездка: {price}");
		L.Add("Your chance of surviving the trip: unknown", "Ваши шансы выжить в поездке: неизвестно");
		L.Add("Your chance of surviving the trip: {n}%", "Ваши шансы выжить в поездке: {n}%");
		L.Add("{name} makes it all the way: unknown", "{name} доедет до конца: неизвестно");
		L.Add("{name} makes it all the way: {n}%", "{name} доедет до конца: {n}%");
		L.Add("Has", "Есть");
		L.Add("Needs", "Нужно");
		L.Add("{who}: health", "{who}: здоровье");
		L.Add("{who}: health (chance {n}%)", "{who}: здоровье (шанс {n}%)");
		L.Add("{who}: food", "{who}: еда");
		L.Add("{who}: water", "{who}: вода");
		L.Add("fuel (tanks + canisters)", "топливо (баки + канистры)");
		L.Add("{n} L", "{n} л");
		L.Add("spare wheel or repair kit", "запаска или ремкомплект");
		L.Add("yes", "да");
		L.Add("no", "нет");
		L.Add("Not enough: {why}", "Не хватает: {why}");
		L.Add("Ready anyway = the road decides.", "Готовы всё равно? Тогда решит дорога.");
		L.Add("You can't travel like this.", "В таком виде ехать нельзя.");
		L.Add("not ready", "не готов");
		L.Add("READY", "ГОТОВ");
		L.Add("[R] Ready", "[R] Готов");
		L.Add("[N] Not ready", "[N] Не готов");
		L.Add("Everyone has to be ready in time, or nobody goes. Not ready calls it off.", "Все должны успеть подтвердить готовность, иначе никто не едет. «Не готов» отменяет поездку.");
		L.Add("How does this work? What should I bring?", "Как это работает? Что взять с собой?");
	}
}
