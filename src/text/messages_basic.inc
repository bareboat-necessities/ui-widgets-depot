// Copyright (c) 2026 Mikhail Grushinskiy

// The texts that are not specific to boats, in the order of Language. {0}, {1} and {2} stand for values.
// Data quality
{Message::estimated_short, {
  "EST", // en
  "EST.", // es
  "EST.", // fr
  "ОЦЕН.", // ru
  "GESCH.", // de
  "EST.", // pt
  "STIM.", // it
  "GESCH.", // nl
  "EST.", // nb
  "UPPSK.", // sv
  "ARVIO", // fi
  "推定", // ja
  "추정", // ko
  "SZAC.", // pl
  "ОЦІН.", // uk
  "TAHMİNİ", // tr
  "تقديري", // ar
  "ΕΚΤ.", // el
  "估计", // zh
  "تخمینی", // fa
  "ПРОЦ.", // sr
  "ODHAD", // cs
  "EST.", // ro
  "BECS.", // hu
}},
{Message::stale, {
  "STALE", // en
  "ANTIGUO", // es
  "PÉRIMÉ", // fr
  "УСТАР.", // ru
  "ALT", // de
  "ANTIGO", // pt
  "VECCHIO", // it
  "OUD", // nl
  "GAMMEL", // nb
  "GAMMAL", // sv
  "VANHA", // fi
  "古い", // ja
  "오래됨", // ko
  "STARE", // pl
  "ЗАСТАР.", // uk
  "ESKİ", // tr
  "قديم", // ar
  "ΠΑΛΙΟ", // el
  "过期", // zh
  "قدیمی", // fa
  "ЗАСТАР.", // sr
  "ZASTAR.", // cs
  "VECHI", // ro
  "RÉGI", // hu
}},
{Message::invalid, {
  "INVALID", // en
  "NO VÁLIDO", // es
  "INVALIDE", // fr
  "НЕВЕРНО", // ru
  "UNGÜLTIG", // de
  "INVÁLIDO", // pt
  "NON VALIDO", // it
  "ONGELDIG", // nl
  "UGYLDIG", // nb
  "OGILTIGT", // sv
  "VIRHE", // fi
  "無効", // ja
  "무효", // ko
  "BŁĄD", // pl
  "ХИБНО", // uk
  "GEÇERSİZ", // tr
  "غير صالح", // ar
  "ΑΚΥΡΟ", // el
  "无效", // zh
  "نامعتبر", // fa
  "НЕВАЖЕЋЕ", // sr
  "NEPLATNÉ", // cs
  "NEVALID", // ro
  "HIBÁS", // hu
}},
{Message::confidence, {
  "CONF {0}", // en
  "CONF. {0}", // es
  "CONF. {0}", // fr
  "ДОСТ. {0}", // ru
  "KONF. {0}", // de
  "CONF. {0}", // pt
  "CONF. {0}", // it
  "BETR. {0}", // nl
  "KONF. {0}", // nb
  "KONF. {0}", // sv
  "LUOT. {0}", // fi
  "信頼度 {0}", // ja
  "신뢰도 {0}", // ko
  "UFNOŚĆ {0}", // pl
  "ДОСТ. {0}", // uk
  "GÜVEN {0}", // tr
  "الثقة {0}", // ar
  "ΕΜΠΙΣΤ. {0}", // el
  "置信度 {0}", // zh
  "اطمینان {0}", // fa
  "ПОУЗД. {0}", // sr
  "SPOL. {0}", // cs
  "ÎNCR. {0}", // ro
  "MEGB. {0}", // hu
}},
// A value beyond the scale
{Message::limit, {
  "LIMIT", // en
  "LÍMITE", // es
  "LIMITE", // fr
  "ПРЕДЕЛ", // ru
  "LIMIT", // de
  "LIMITE", // pt
  "LIMITE", // it
  "LIMIET", // nl
  "GRENSE", // nb
  "GRÄNS", // sv
  "RAJA", // fi
  "超過", // ja
  "초과", // ko
  "LIMIT", // pl
  "МЕЖА", // uk
  "SINIR", // tr
  "تجاوز الحد", // ar
  "ΟΡΙΟ", // el
  "超限", // zh
  "خارج از حد", // fa
  "ЛИМИТ", // sr
  "LIMIT", // cs
  "LIMITĂ", // ro
  "HATÁR", // hu
}},
{Message::low, {
  "LOW", // en
  "BAJO", // es
  "BAS", // fr
  "НИЗКО", // ru
  "NIEDRIG", // de
  "BAIXO", // pt
  "BASSO", // it
  "LAAG", // nl
  "LAV", // nb
  "LÅGT", // sv
  "MATALA", // fi
  "低", // ja
  "낮음", // ko
  "NISKO", // pl
  "НИЗЬКО", // uk
  "DÜŞÜK", // tr
  "منخفض", // ar
  "ΧΑΜΗΛΟ", // el
  "低", // zh
  "پایین", // fa
  "НИСКО", // sr
  "NÍZKO", // cs
  "SCĂZUT", // ro
  "ALACSONY", // hu
}},
{Message::high, {
  "HIGH", // en
  "ALTO", // es
  "HAUT", // fr
  "ВЫСОКО", // ru
  "HOCH", // de
  "ALTO", // pt
  "ALTO", // it
  "HOOG", // nl
  "HØY", // nb
  "HÖGT", // sv
  "KORKEA", // fi
  "高", // ja
  "높음", // ko
  "WYSOKO", // pl
  "ВИСОКО", // uk
  "YÜKSEK", // tr
  "مرتفع", // ar
  "ΥΨΗΛΟ", // el
  "高", // zh
  "بالا", // fa
  "ВИСОКО", // sr
  "VYSOKO", // cs
  "RIDICAT", // ro
  "MAGAS", // hu
}},
// Weather
{Message::air_temperature, {
  "AIR TEMPERATURE", // en
  "TEMPERATURA DEL AIRE", // es
  "TEMPÉRATURE DE L’AIR", // fr
  "ТЕМПЕРАТУРА ВОЗДУХА", // ru
  "LUFTTEMPERATUR", // de
  "TEMPERATURA DO AR", // pt
  "TEMPERATURA DELL’ARIA", // it
  "LUCHTTEMPERATUUR", // nl
  "LUFTTEMPERATUR", // nb
  "LUFTTEMPERATUR", // sv
  "ILMAN LÄMPÖTILA", // fi
  "気温", // ja
  "기온", // ko
  "TEMPERATURA POWIETRZA", // pl
  "ТЕМПЕРАТУРА ПОВІТРЯ", // uk
  "HAVA SICAKLIĞI", // tr
  "درجة حرارة الهواء", // ar
  "ΘΕΡΜΟΚΡΑΣΙΑ ΑΕΡΑ", // el
  "气温", // zh
  "دمای هوا", // fa
  "ТЕМПЕРАТУРА ВАЗДУХА", // sr
  "TEPLOTA VZDUCHU", // cs
  "TEMPERATURA AERULUI", // ro
  "LEVEGŐ-HŐMÉRSÉKLET", // hu
}},
{Message::air_pressure, {
  "AIR PRESSURE", // en
  "PRESIÓN ATMOSFÉRICA", // es
  "PRESSION ATMOSPHÉRIQUE", // fr
  "АТМОСФЕРНОЕ ДАВЛЕНИЕ", // ru
  "LUFTDRUCK", // de
  "PRESSÃO ATMOSFÉRICA", // pt
  "PRESSIONE ATMOSFERICA", // it
  "LUCHTDRUK", // nl
  "LUFTTRYKK", // nb
  "LUFTTRYCK", // sv
  "ILMANPAINE", // fi
  "気圧", // ja
  "기압", // ko
  "CIŚNIENIE ATMOSFERYCZNE", // pl
  "АТМОСФЕРНИЙ ТИСК", // uk
  "HAVA BASINCI", // tr
  "الضغط الجوي", // ar
  "ΑΤΜΟΣΦΑΙΡΙΚΗ ΠΙΕΣΗ", // el
  "气压", // zh
  "فشار هوا", // fa
  "ВАЗДУШНИ ПРИТИСАК", // sr
  "TLAK VZDUCHU", // cs
  "PRESIUNE ATMOSFERICĂ", // ro
  "LÉGNYOMÁS", // hu
}},
{Message::relative_humidity, {
  "RELATIVE HUMIDITY", // en
  "HUMEDAD RELATIVA", // es
  "HUMIDITÉ RELATIVE", // fr
  "ОТНОСИТЕЛЬНАЯ ВЛАЖНОСТЬ", // ru
  "RELATIVE FEUCHTE", // de
  "HUMIDADE RELATIVA", // pt
  "UMIDITÀ RELATIVA", // it
  "RELATIEVE VOCHTIGHEID", // nl
  "RELATIV FUKTIGHET", // nb
  "RELATIV FUKTIGHET", // sv
  "SUHTEELLINEN KOSTEUS", // fi
  "相対湿度", // ja
  "상대 습도", // ko
  "WILGOTNOŚĆ WZGLĘDNA", // pl
  "ВІДНОСНА ВОЛОГІСТЬ", // uk
  "BAĞIL NEM", // tr
  "الرطوبة النسبية", // ar
  "ΣΧΕΤΙΚΗ ΥΓΡΑΣΙΑ", // el
  "相对湿度", // zh
  "رطوبت نسبی", // fa
  "РЕЛАТИВНА ВЛАЖНОСТ", // sr
  "RELATIVNÍ VLHKOST", // cs
  "UMIDITATE RELATIVĂ", // ro
  "RELATÍV PÁRATARTALOM", // hu
}},
{Message::wind_speed, {
  "WIND SPEED", // en
  "VELOCIDAD DEL VIENTO", // es
  "VITESSE DU VENT", // fr
  "СКОРОСТЬ ВЕТРА", // ru
  "WINDGESCHWINDIGKEIT", // de
  "VELOCIDADE DO VENTO", // pt
  "VELOCITÀ DEL VENTO", // it
  "WINDSNELHEID", // nl
  "VINDHASTIGHET", // nb
  "VINDHASTIGHET", // sv
  "TUULEN NOPEUS", // fi
  "風速", // ja
  "풍속", // ko
  "PRĘDKOŚĆ WIATRU", // pl
  "ШВИДКІСТЬ ВІТРУ", // uk
  "RÜZGAR HIZI", // tr
  "سرعة الرياح", // ar
  "ΤΑΧΥΤΗΤΑ ΑΝΕΜΟΥ", // el
  "风速", // zh
  "سرعت باد", // fa
  "БРЗИНА ВЕТРА", // sr
  "RYCHLOST VĚTRU", // cs
  "VITEZA VÂNTULUI", // ro
  "SZÉLSEBESSÉG", // hu
}},
{Message::illuminance, {
  "ILLUMINANCE", // en
  "ILUMINANCIA", // es
  "ÉCLAIREMENT", // fr
  "ОСВЕЩЁННОСТЬ", // ru
  "BELEUCHTUNGSSTÄRKE", // de
  "ILUMINÂNCIA", // pt
  "ILLUMINAMENTO", // it
  "VERLICHTINGSSTERKTE", // nl
  "BELYSNINGSSTYRKE", // nb
  "BELYSNINGSSTYRKA", // sv
  "VALAISTUSVOIMAKKUUS", // fi
  "照度", // ja
  "조도", // ko
  "NATĘŻENIE OŚWIETLENIA", // pl
  "ОСВІТЛЕНІСТЬ", // uk
  "AYDINLIK ŞİDDETİ", // tr
  "شدة الإضاءة", // ar
  "ΕΝΤΑΣΗ ΦΩΤΙΣΜΟΥ", // el
  "照度", // zh
  "شدت روشنایی", // fa
  "ОСВЕТЉЕНОСТ", // sr
  "OSVĚTLENÍ", // cs
  "ILUMINARE", // ro
  "MEGVILÁGÍTÁS", // hu
}},
{Message::solar_radiation, {
  "SOLAR RADIATION", // en
  "RADIACIÓN SOLAR", // es
  "RAYONNEMENT SOLAIRE", // fr
  "СОЛНЕЧНАЯ РАДИАЦИЯ", // ru
  "SONNENSTRAHLUNG", // de
  "RADIAÇÃO SOLAR", // pt
  "RADIAZIONE SOLARE", // it
  "ZONNESTRALING", // nl
  "SOLSTRÅLING", // nb
  "SOLSTRÅLNING", // sv
  "AURINGON SÄTEILY", // fi
  "日射量", // ja
  "일사량", // ko
  "PROMIENIOWANIE SŁONECZNE", // pl
  "СОНЯЧНА РАДІАЦІЯ", // uk
  "GÜNEŞ IŞINIMI", // tr
  "الإشعاع الشمسي", // ar
  "ΗΛΙΑΚΗ ΑΚΤΙΝΟΒΟΛΙΑ", // el
  "太阳辐射", // zh
  "تابش خورشید", // fa
  "СУНЧЕВО ЗРАЧЕЊЕ", // sr
  "SLUNEČNÍ ZÁŘENÍ", // cs
  "RADIAȚIE SOLARĂ", // ro
  "NAPSUGÁRZÁS", // hu
}},
// Moon and sun
{Message::moon_phase, {
  "MOON PHASE", // en
  "FASE LUNAR", // es
  "PHASE DE LA LUNE", // fr
  "ФАЗА ЛУНЫ", // ru
  "MONDPHASE", // de
  "FASE DA LUA", // pt
  "FASE LUNARE", // it
  "MAANFASE", // nl
  "MÅNEFASE", // nb
  "MÅNFAS", // sv
  "KUUN VAIHE", // fi
  "月相", // ja
  "달 위상", // ko
  "FAZA KSIĘŻYCA", // pl
  "ФАЗА МІСЯЦЯ", // uk
  "AY EVRESİ", // tr
  "طور القمر", // ar
  "ΦΑΣΗ ΣΕΛΗΝΗΣ", // el
  "月相", // zh
  "فاز ماه", // fa
  "МЕСЕЧЕВА МЕНА", // sr
  "FÁZE MĚSÍCE", // cs
  "FAZA LUNII", // ro
  "HOLDFÁZIS", // hu
}},
{Message::new_moon, {
  "New moon", // en
  "Luna nueva", // es
  "Nouvelle lune", // fr
  "Новолуние", // ru
  "Neumond", // de
  "Lua nova", // pt
  "Luna nuova", // it
  "Nieuwe maan", // nl
  "Nymåne", // nb
  "Nymåne", // sv
  "Uusikuu", // fi
  "新月", // ja
  "삭", // ko
  "Nów", // pl
  "Новий місяць", // uk
  "Yeni ay", // tr
  "محاق", // ar
  "Νέα σελήνη", // el
  "新月", // zh
  "ماه نو", // fa
  "Млад месец", // sr
  "Nov", // cs
  "Lună nouă", // ro
  "Újhold", // hu
}},
{Message::waxing_crescent, {
  "Waxing crescent", // en
  "Luna creciente", // es
  "Premier croissant", // fr
  "Растущий серп", // ru
  "Zunehmende Sichel", // de
  "Crescente côncava", // pt
  "Luna crescente", // it
  "Wassende sikkel", // nl
  "Voksende månesigd", // nb
  "Tilltagande månskära", // sv
  "Kasvava sirppi", // fi
  "三日月", // ja
  "초승달", // ko
  "Sierp przybywający", // pl
  "Зростаючий серп", // uk
  "Büyüyen hilal", // tr
  "هلال متزايد", // ar
  "Αύξων μηνίσκος", // el
  "蛾眉月", // zh
  "هلال افزاینده", // fa
  "Растући срп", // sr
  "Dorůstající srpek", // cs
  "Semilună în creștere", // ro
  "Növő holdsarló", // hu
}},
{Message::first_quarter, {
  "First quarter", // en
  "Cuarto creciente", // es
  "Premier quartier", // fr
  "Первая четверть", // ru
  "Erstes Viertel", // de
  "Quarto crescente", // pt
  "Primo quarto", // it
  "Eerste kwartier", // nl
  "Første kvarter", // nb
  "Första kvarteret", // sv
  "Ensimmäinen neljännes", // fi
  "上弦の月", // ja
  "상현달", // ko
  "Pierwsza kwadra", // pl
  "Перша чверть", // uk
  "İlk dördün", // tr
  "التربيع الأول", // ar
  "Πρώτο τέταρτο", // el
  "上弦月", // zh
  "تربیع اول", // fa
  "Прва четврт", // sr
  "První čtvrť", // cs
  "Primul pătrar", // ro
  "Első negyed", // hu
}},
{Message::waxing_gibbous, {
  "Waxing gibbous", // en
  "Gibosa creciente", // es
  "Gibbeuse croissante", // fr
  "Растущая луна", // ru
  "Zunehmender Mond", // de
  "Crescente gibosa", // pt
  "Gibbosa crescente", // it
  "Wassende maan", // nl
  "Voksende måne", // nb
  "Tilltagande måne", // sv
  "Kasvava kuu", // fi
  "十三夜月", // ja
  "차오르는 달", // ko
  "Przybywający księżyc garbaty", // pl
  "Зростаючий місяць", // uk
  "Büyüyen şişkin ay", // tr
  "أحدب متزايد", // ar
  "Αύξων αμφίκυρτος", // el
  "盈凸月", // zh
  "کوژماه افزاینده", // fa
  "Растући месец", // sr
  "Dorůstající měsíc", // cs
  "Gibboasă în creștere", // ro
  "Növő hold", // hu
}},
{Message::full_moon, {
  "Full moon", // en
  "Luna llena", // es
  "Pleine lune", // fr
  "Полнолуние", // ru
  "Vollmond", // de
  "Lua cheia", // pt
  "Luna piena", // it
  "Volle maan", // nl
  "Fullmåne", // nb
  "Fullmåne", // sv
  "Täysikuu", // fi
  "満月", // ja
  "보름달", // ko
  "Pełnia", // pl
  "Повня", // uk
  "Dolunay", // tr
  "بدر", // ar
  "Πανσέληνος", // el
  "满月", // zh
  "ماه کامل", // fa
  "Пун месец", // sr
  "Úplněk", // cs
  "Lună plină", // ro
  "Telihold", // hu
}},
{Message::waning_gibbous, {
  "Waning gibbous", // en
  "Gibosa menguante", // es
  "Gibbeuse décroissante", // fr
  "Убывающая луна", // ru
  "Abnehmender Mond", // de
  "Minguante gibosa", // pt
  "Gibbosa calante", // it
  "Afnemende maan", // nl
  "Avtagende måne", // nb
  "Avtagande måne", // sv
  "Vähenevä kuu", // fi
  "寝待月", // ja
  "기우는 달", // ko
  "Ubywający księżyc garbaty", // pl
  "Спадний місяць", // uk
  "Küçülen şişkin ay", // tr
  "أحدب متناقص", // ar
  "Φθίνων αμφίκυρτος", // el
  "亏凸月", // zh
  "کوژماه کاهنده", // fa
  "Опадајући месец", // sr
  "Couvající měsíc", // cs
  "Gibboasă în descreștere", // ro
  "Fogyó hold", // hu
}},
{Message::last_quarter, {
  "Last quarter", // en
  "Cuarto menguante", // es
  "Dernier quartier", // fr
  "Последняя четверть", // ru
  "Letztes Viertel", // de
  "Quarto minguante", // pt
  "Ultimo quarto", // it
  "Laatste kwartier", // nl
  "Siste kvarter", // nb
  "Sista kvarteret", // sv
  "Viimeinen neljännes", // fi
  "下弦の月", // ja
  "하현달", // ko
  "Ostatnia kwadra", // pl
  "Остання чверть", // uk
  "Son dördün", // tr
  "التربيع الأخير", // ar
  "Τελευταίο τέταρτο", // el
  "下弦月", // zh
  "تربیع دوم", // fa
  "Последња четврт", // sr
  "Poslední čtvrť", // cs
  "Ultimul pătrar", // ro
  "Utolsó negyed", // hu
}},
{Message::waning_crescent, {
  "Waning crescent", // en
  "Luna menguante", // es
  "Dernier croissant", // fr
  "Убывающий серп", // ru
  "Abnehmende Sichel", // de
  "Minguante côncava", // pt
  "Luna calante", // it
  "Afnemende sikkel", // nl
  "Avtagende månesigd", // nb
  "Avtagande månskära", // sv
  "Vähenevä sirppi", // fi
  "有明月", // ja
  "그믐달", // ko
  "Sierp ubywający", // pl
  "Спадний серп", // uk
  "Küçülen hilal", // tr
  "هلال متناقص", // ar
  "Φθίνων μηνίσκος", // el
  "残月", // zh
  "هلال کاهنده", // fa
  "Опадајући срп", // sr
  "Couvající srpek", // cs
  "Semilună în descreștere", // ro
  "Fogyó holdsarló", // hu
}},
{Message::illuminated, {
  "{0}% illuminated", // en
  "{0}% iluminada", // es
  "Éclairée à {0} %", // fr
  "Освещено {0}%", // ru
  "{0} % beleuchtet", // de
  "{0}% iluminada", // pt
  "Illuminata al {0}%", // it
  "{0}% verlicht", // nl
  "{0} % belyst", // nb
  "{0} % belyst", // sv
  "Valaistu {0} %", // fi
  "輝面比 {0}%", // ja
  "조명률 {0}%", // ko
  "Oświetlenie {0}%", // pl
  "Освітлено {0}%", // uk
  "%{0} aydınlık", // tr
  "الإضاءة {0}%", // ar
  "Φωτισμός {0}%", // el
  "照亮 {0}%", // zh
  "روشنایی {0}%", // fa
  "Осветљено {0}%", // sr
  "Osvětleno {0} %", // cs
  "Iluminată {0}%", // ro
  "Megvilágítva: {0}%", // hu
}},
{Message::sunrise_and_sunset, {
  "SUNRISE & SUNSET", // en
  "SALIDA Y PUESTA DEL SOL", // es
  "LEVER ET COUCHER DU SOLEIL", // fr
  "ВОСХОД И ЗАКАТ", // ru
  "AUF- UND UNTERGANG", // de
  "NASCER E PÔR DO SOL", // pt
  "ALBA E TRAMONTO", // it
  "ZON OP EN ONDER", // nl
  "SOL OPP OG NED", // nb
  "SOL UPP OCH NED", // sv
  "AURINGON NOUSU JA LASKU", // fi
  "日の出・日の入り", // ja
  "일출·일몰", // ko
  "WSCHÓD I ZACHÓD SŁOŃCA", // pl
  "СХІД І ЗАХІД СОНЦЯ", // uk
  "GÜN DOĞUMU VE BATIMI", // tr
  "الشروق والغروب", // ar
  "ΑΝΑΤΟΛΗ ΚΑΙ ΔΥΣΗ", // el
  "日出与日落", // zh
  "طلوع و غروب", // fa
  "ИЗЛАЗАК И ЗАЛАЗАК СУНЦА", // sr
  "VÝCHOD A ZÁPAD SLUNCE", // cs
  "RĂSĂRIT ȘI APUS", // ro
  "NAPKELTE ÉS NAPNYUGTA", // hu
}},
{Message::sunrise, {
  "SUNRISE", // en
  "SALIDA", // es
  "LEVER", // fr
  "ВОСХОД", // ru
  "AUFGANG", // de
  "NASCER DO SOL", // pt
  "ALBA", // it
  "ZONSOPKOMST", // nl
  "SOLOPPGANG", // nb
  "SOLUPPGÅNG", // sv
  "NOUSU", // fi
  "日の出", // ja
  "일출", // ko
  "WSCHÓD", // pl
  "СХІД", // uk
  "GÜN DOĞUMU", // tr
  "الشروق", // ar
  "ΑΝΑΤΟΛΗ", // el
  "日出", // zh
  "طلوع", // fa
  "ИЗЛАЗАК", // sr
  "VÝCHOD", // cs
  "RĂSĂRIT", // ro
  "NAPKELTE", // hu
}},
{Message::sunset, {
  "SUNSET", // en
  "PUESTA", // es
  "COUCHER", // fr
  "ЗАКАТ", // ru
  "UNTERGANG", // de
  "PÔR DO SOL", // pt
  "TRAMONTO", // it
  "ZONSONDERGANG", // nl
  "SOLNEDGANG", // nb
  "SOLNEDGÅNG", // sv
  "LASKU", // fi
  "日の入り", // ja
  "일몰", // ko
  "ZACHÓD", // pl
  "ЗАХІД", // uk
  "GÜN BATIMI", // tr
  "الغروب", // ar
  "ΔΥΣΗ", // el
  "日落", // zh
  "غروب", // fa
  "ЗАЛАЗАК", // sr
  "ZÁPAD", // cs
  "APUS", // ro
  "NAPNYUGTA", // hu
}},
{Message::polar_day, {
  "POLAR DAY", // en
  "DÍA POLAR", // es
  "JOUR POLAIRE", // fr
  "ПОЛЯРНЫЙ ДЕНЬ", // ru
  "POLARTAG", // de
  "DIA POLAR", // pt
  "GIORNO POLARE", // it
  "POOLDAG", // nl
  "MIDNATTSSOL", // nb
  "MIDNATTSSOL", // sv
  "YÖTÖN YÖ", // fi
  "白夜", // ja
  "백야", // ko
  "DZIEŃ POLARNY", // pl
  "ПОЛЯРНИЙ ДЕНЬ", // uk
  "KUTUP GÜNDÜZÜ", // tr
  "النهار القطبي", // ar
  "ΠΟΛΙΚΗ ΗΜΕΡΑ", // el
  "极昼", // zh
  "روز قطبی", // fa
  "ПОЛАРНИ ДАН", // sr
  "POLÁRNÍ DEN", // cs
  "ZI POLARĂ", // ro
  "SARKI NAPPAL", // hu
}},
{Message::polar_night, {
  "POLAR NIGHT", // en
  "NOCHE POLAR", // es
  "NUIT POLAIRE", // fr
  "ПОЛЯРНАЯ НОЧЬ", // ru
  "POLARNACHT", // de
  "NOITE POLAR", // pt
  "NOTTE POLARE", // it
  "POOLNACHT", // nl
  "MØRKETID", // nb
  "POLARNATT", // sv
  "KAAMOS", // fi
  "極夜", // ja
  "극야", // ko
  "NOC POLARNA", // pl
  "ПОЛЯРНА НІЧ", // uk
  "KUTUP GECESİ", // tr
  "الليل القطبي", // ar
  "ΠΟΛΙΚΗ ΝΥΧΤΑ", // el
  "极夜", // zh
  "شب قطبی", // fa
  "ПОЛАРНА НОЋ", // sr
  "POLÁRNÍ NOC", // cs
  "NOAPTE POLARĂ", // ro
  "SARKI ÉJSZAKA", // hu
}},
{Message::local_time, {
  "LOCAL TIME", // en
  "HORA LOCAL", // es
  "HEURE LOCALE", // fr
  "МЕСТНОЕ ВРЕМЯ", // ru
  "ORTSZEIT", // de
  "HORA LOCAL", // pt
  "ORA LOCALE", // it
  "LOKALE TIJD", // nl
  "LOKAL TID", // nb
  "LOKAL TID", // sv
  "PAIKALLISAIKA", // fi
  "現地時刻", // ja
  "현지 시각", // ko
  "CZAS LOKALNY", // pl
  "МІСЦЕВИЙ ЧАС", // uk
  "YEREL SAAT", // tr
  "التوقيت المحلي", // ar
  "ΤΟΠΙΚΗ ΩΡΑ", // el
  "当地时间", // zh
  "وقت محلی", // fa
  "ЛОКАЛНО ВРЕМЕ", // sr
  "MÍSTNÍ ČAS", // cs
  "ORA LOCALĂ", // ro
  "HELYI IDŐ", // hu
}},
{Message::sun_readout, {
  "Sunrise {0}, sunset {1}", // en
  "Salida {0}, puesta {1}", // es
  "Lever {0}, coucher {1}", // fr
  "Восход {0}, закат {1}", // ru
  "Aufgang {0}, Untergang {1}", // de
  "Nascer do sol {0}, pôr do sol {1}", // pt
  "Alba {0}, tramonto {1}", // it
  "Zonsopkomst {0}, zonsondergang {1}", // nl
  "Soloppgang {0}, solnedgang {1}", // nb
  "Soluppgång {0}, solnedgång {1}", // sv
  "Auringonnousu {0}, auringonlasku {1}", // fi
  "日の出 {0}、日の入り {1}", // ja
  "일출 {0}, 일몰 {1}", // ko
  "Wschód {0}, zachód {1}", // pl
  "Схід {0}, захід {1}", // uk
  "Gün doğumu {0}, gün batımı {1}", // tr
  "الشروق {0}، الغروب {1}", // ar
  "Ανατολή {0}, δύση {1}", // el
  "日出 {0}，日落 {1}", // zh
  "طلوع {0}، غروب {1}", // fa
  "Излазак {0}, залазак {1}", // sr
  "Východ {0}, západ {1}", // cs
  "Răsărit {0}, apus {1}", // ro
  "Napkelte {0}, napnyugta {1}", // hu
}},
// Directions
{Message::compass, {
  "COMPASS", // en
  "COMPÁS", // es
  "COMPAS", // fr
  "КОМПАС", // ru
  "KOMPASS", // de
  "BÚSSOLA", // pt
  "BUSSOLA", // it
  "KOMPAS", // nl
  "KOMPASS", // nb
  "KOMPASS", // sv
  "KOMPASSI", // fi
  "コンパス", // ja
  "나침반", // ko
  "KOMPAS", // pl
  "КОМПАС", // uk
  "PUSULA", // tr
  "البوصلة", // ar
  "ΠΥΞΙΔΑ", // el
  "罗盘", // zh
  "قطب‌نما", // fa
  "КОМПАС", // sr
  "KOMPAS", // cs
  "BUSOLĂ", // ro
  "IRÁNYTŰ", // hu
}},
{Message::true_north, {
  "TRUE", // en
  "VERDADERO", // es
  "VRAI", // fr
  "ИСТИННЫЙ", // ru
  "RECHTWEISEND", // de
  "VERDADEIRO", // pt
  "VERA", // it
  "WAAR", // nl
  "RETTVISENDE", // nb
  "RÄTTVISANDE", // sv
  "TOSI", // fi
  "真方位", // ja
  "진방위", // ko
  "RZECZYWISTY", // pl
  "ІСТИННИЙ", // uk
  "GERÇEK", // tr
  "حقيقي", // ar
  "ΑΛΗΘΗΣ", // el
  "真航向", // zh
  "حقیقی", // fa
  "ПРАВИ", // sr
  "ZEMĚPISNÝ", // cs
  "ADEVĂRAT", // ro
  "VALÓDI", // hu
}},
{Message::magnetic_north, {
  "MAG", // en
  "MAGNÉTICO", // es
  "MAGNÉTIQUE", // fr
  "МАГНИТНЫЙ", // ru
  "MISSWEISEND", // de
  "MAGNÉTICO", // pt
  "MAGNETICA", // it
  "MAGNETISCH", // nl
  "MISVISENDE", // nb
  "MISSVISANDE", // sv
  "MAGNEETTINEN", // fi
  "磁方位", // ja
  "자방위", // ko
  "MAGNETYCZNY", // pl
  "МАГНІТНИЙ", // uk
  "MANYETİK", // tr
  "مغناطيسي", // ar
  "ΜΑΓΝΗΤΙΚΗ", // el
  "磁航向", // zh
  "مغناطیسی", // fa
  "МАГНЕТНИ", // sr
  "MAGNETICKÝ", // cs
  "MAGNETIC", // ro
  "MÁGNESES", // hu
}},
{Message::north, {
  "N", // en
  "N", // es
  "N", // fr
  "С", // ru
  "N", // de
  "N", // pt
  "N", // it
  "N", // nl
  "N", // nb
  "N", // sv
  "P", // fi
  "北", // ja
  "북", // ko
  "N", // pl
  "Пн", // uk
  "K", // tr
  "ش", // ar
  "Β", // el
  "北", // zh
  "ش", // fa
  "С", // sr
  "S", // cs
  "N", // ro
  "É", // hu
}},
{Message::east, {
  "E", // en
  "E", // es
  "E", // fr
  "В", // ru
  "O", // de
  "E", // pt
  "E", // it
  "O", // nl
  "Ø", // nb
  "O", // sv
  "I", // fi
  "東", // ja
  "동", // ko
  "E", // pl
  "Сх", // uk
  "D", // tr
  "ق", // ar
  "Α", // el
  "东", // zh
  "ق", // fa
  "И", // sr
  "V", // cs
  "E", // ro
  "K", // hu
}},
{Message::south, {
  "S", // en
  "S", // es
  "S", // fr
  "Ю", // ru
  "S", // de
  "S", // pt
  "S", // it
  "Z", // nl
  "S", // nb
  "S", // sv
  "E", // fi
  "南", // ja
  "남", // ko
  "S", // pl
  "Пд", // uk
  "G", // tr
  "ج", // ar
  "Ν", // el
  "南", // zh
  "ج", // fa
  "Ј", // sr
  "J", // cs
  "S", // ro
  "D", // hu
}},
{Message::west, {
  "W", // en
  "O", // es
  "O", // fr
  "З", // ru
  "W", // de
  "O", // pt
  "O", // it
  "W", // nl
  "V", // nb
  "V", // sv
  "L", // fi
  "西", // ja
  "서", // ko
  "W", // pl
  "Зх", // uk
  "B", // tr
  "غ", // ar
  "Δ", // el
  "西", // zh
  "غ", // fa
  "З", // sr
  "Z", // cs
  "V", // ro
  "Ny", // hu
}},
{Message::direction_status, {
  "DIRECTION {0}", // en
  "DIRECCIÓN {0}", // es
  "DIRECTION {0}", // fr
  "НАПРАВЛЕНИЕ: {0}", // ru
  "RICHTUNG {0}", // de
  "DIREÇÃO {0}", // pt
  "DIREZIONE {0}", // it
  "RICHTING {0}", // nl
  "RETNING {0}", // nb
  "RIKTNING {0}", // sv
  "SUUNTA {0}", // fi
  "方向 {0}", // ja
  "방향 {0}", // ko
  "KIERUNEK {0}", // pl
  "НАПРЯМОК: {0}", // uk
  "YÖN {0}", // tr
  "الاتجاه {0}", // ar
  "ΚΑΤΕΥΘΥΝΣΗ {0}", // el
  "方向 {0}", // zh
  "جهت {0}", // fa
  "СМЕР {0}", // sr
  "SMĚR {0}", // cs
  "DIRECȚIE {0}", // ro
  "IRÁNY {0}", // hu
}},
// Time and power
{Message::clock, {
  "CLOCK", // en
  "RELOJ", // es
  "HORLOGE", // fr
  "ЧАСЫ", // ru
  "UHR", // de
  "RELÓGIO", // pt
  "OROLOGIO", // it
  "KLOK", // nl
  "KLOKKE", // nb
  "KLOCKA", // sv
  "KELLO", // fi
  "時計", // ja
  "시계", // ko
  "ZEGAR", // pl
  "ГОДИННИК", // uk
  "SAAT", // tr
  "الساعة", // ar
  "ΡΟΛΟΪ", // el
  "时钟", // zh
  "ساعت", // fa
  "САТ", // sr
  "HODINY", // cs
  "CEAS", // ro
  "ÓRA", // hu
}},
{Message::electrical, {
  "ELECTRICAL", // en
  "ELECTRICIDAD", // es
  "ÉLECTRICITÉ", // fr
  "ЭЛЕКТРОСИСТЕМА", // ru
  "ELEKTRIK", // de
  "ELETRICIDADE", // pt
  "IMPIANTO ELETTRICO", // it
  "ELEKTRA", // nl
  "ELEKTRISK", // nb
  "EL", // sv
  "SÄHKÖ", // fi
  "電力", // ja
  "전력", // ko
  "ELEKTRYKA", // pl
  "ЕЛЕКТРОСИСТЕМА", // uk
  "ELEKTRİK", // tr
  "الكهرباء", // ar
  "ΗΛΕΚΤΡΙΚΑ", // el
  "电力", // zh
  "برق", // fa
  "ЕЛЕКТРИКА", // sr
  "ELEKTŘINA", // cs
  "ELECTRICITATE", // ro
  "VILLAMOS RENDSZER", // hu
}},
{Message::inverter, {
  "Inverter", // en
  "Inversor", // es
  "Convertisseur", // fr
  "Инвертор", // ru
  "Wechselrichter", // de
  "Inversor", // pt
  "Inverter", // it
  "Omvormer", // nl
  "Inverter", // nb
  "Växelriktare", // sv
  "Invertteri", // fi
  "インバーター", // ja
  "인버터", // ko
  "Przetwornica", // pl
  "Інвертор", // uk
  "İnvertör", // tr
  "العاكس", // ar
  "Μετατροπέας", // el
  "逆变器", // zh
  "اینورتر", // fa
  "Инвертор", // sr
  "Měnič", // cs
  "Invertor", // ro
  "Inverter", // hu
}},
{Message::ac_load, {
  "AC load", // en
  "Cargas CA", // es
  "Charge CA", // fr
  "Нагрузка AC", // ru
  "AC-Last", // de
  "Carga CA", // pt
  "Carico CA", // it
  "AC-last", // nl
  "AC-last", // nb
  "AC-last", // sv
  "AC-kuorma", // fi
  "AC負荷", // ja
  "AC 부하", // ko
  "Obciążenie AC", // pl
  "Навантаження AC", // uk
  "AC yük", // tr
  "حمل AC", // ar
  "Φορτίο AC", // el
  "交流负载", // zh
  "بار AC", // fa
  "AC потрошачи", // sr
  "Zátěž AC", // cs
  "Sarcină CA", // ro
  "AC-terhelés", // hu
}},
{Message::dc_load, {
  "DC load", // en
  "Cargas CC", // es
  "Charge CC", // fr
  "Нагрузка DC", // ru
  "DC-Last", // de
  "Carga CC", // pt
  "Carico CC", // it
  "DC-last", // nl
  "DC-last", // nb
  "DC-last", // sv
  "DC-kuorma", // fi
  "DC負荷", // ja
  "DC 부하", // ko
  "Obciążenie DC", // pl
  "Навантаження DC", // uk
  "DC yük", // tr
  "حمل DC", // ar
  "Φορτίο DC", // el
  "直流负载", // zh
  "بار DC", // fa
  "DC потрошачи", // sr
  "Zátěž DC", // cs
  "Sarcină CC", // ro
  "DC-terhelés", // hu
}},
{Message::battery, {
  "Battery", // en
  "Batería", // es
  "Batterie", // fr
  "Аккумулятор", // ru
  "Batterie", // de
  "Bateria", // pt
  "Batteria", // it
  "Accu", // nl
  "Batteri", // nb
  "Batteri", // sv
  "Akku", // fi
  "バッテリー", // ja
  "배터리", // ko
  "Akumulator", // pl
  "Акумулятор", // uk
  "Akü", // tr
  "البطارية", // ar
  "Μπαταρία", // el
  "电池", // zh
  "باتری", // fa
  "Батерија", // sr
  "Baterie", // cs
  "Baterie", // ro
  "Akkumulátor", // hu
}},
{Message::solar_power, {
  "Solar PV", // en
  "Solar", // es
  "Solaire", // fr
  "Солн. панели", // ru
  "Solar", // de
  "Solar", // pt
  "Solare", // it
  "Zonnepanelen", // nl
  "Solceller", // nb
  "Solceller", // sv
  "Aurinkopaneelit", // fi
  "太陽光", // ja
  "태양광", // ko
  "Panele PV", // pl
  "Сонячні панелі", // uk
  "Güneş", // tr
  "الطاقة الشمسية", // ar
  "Φωτοβολταϊκά", // el
  "太阳能", // zh
  "خورشیدی", // fa
  "Соларни панели", // sr
  "Solární", // cs
  "Solar", // ro
  "Napelem", // hu
}},
// Charts
{Message::history_of, {
  "{0} HISTORY", // en
  "{0} · HISTORIAL", // es
  "{0} · HISTORIQUE", // fr
  "{0} · ИСТОРИЯ", // ru
  "{0} · VERLAUF", // de
  "{0} · HISTÓRICO", // pt
  "{0} · STORICO", // it
  "{0} · VERLOOP", // nl
  "{0} · HISTORIKK", // nb
  "{0} · HISTORIK", // sv
  "{0} · HISTORIA", // fi
  "{0}の履歴", // ja
  "{0} 기록", // ko
  "{0} · HISTORIA", // pl
  "{0} · ІСТОРІЯ", // uk
  "{0} · GEÇMİŞ", // tr
  "{0} · السجل", // ar
  "{0} · ΙΣΤΟΡΙΚΟ", // el
  "{0}历史", // zh
  "{0} · تاریخچه", // fa
  "{0} · ИСТОРИЈА", // sr
  "{0} · HISTORIE", // cs
  "{0} · ISTORIC", // ro
  "{0} · ELŐZMÉNYEK", // hu
}},
{Message::forecast_of, {
  "{0} FORECAST", // en
  "{0} · PREDICCIÓN", // es
  "{0} · PRÉVISION", // fr
  "{0} · ПРОГНОЗ", // ru
  "{0} · VORHERSAGE", // de
  "{0} · PREVISÃO", // pt
  "{0} · PREVISIONE", // it
  "{0} · VOORSPELLING", // nl
  "{0} · PROGNOSE", // nb
  "{0} · PROGNOS", // sv
  "{0} · ENNUSTE", // fi
  "{0}の予測", // ja
  "{0} 예측", // ko
  "{0} · PROGNOZA", // pl
  "{0} · ПРОГНОЗ", // uk
  "{0} · TAHMİN", // tr
  "{0} · التنبؤ", // ar
  "{0} · ΠΡΟΒΛΕΨΗ", // el
  "{0}预报", // zh
  "{0} · پیش‌بینی", // fa
  "{0} · ПРОГНОЗА", // sr
  "{0} · PŘEDPOVĚĎ", // cs
  "{0} · PREDICȚIE", // ro
  "{0} · ELŐREJELZÉS", // hu
}},
{Message::now, {
  "NOW", // en
  "AHORA", // es
  "MAINTENANT", // fr
  "СЕЙЧАС", // ru
  "JETZT", // de
  "AGORA", // pt
  "ORA", // it
  "NU", // nl
  "NÅ", // nb
  "NU", // sv
  "NYT", // fi
  "現在", // ja
  "현재", // ko
  "TERAZ", // pl
  "ЗАРАЗ", // uk
  "ŞİMDİ", // tr
  "الآن", // ar
  "ΤΩΡΑ", // el
  "现在", // zh
  "اکنون", // fa
  "САДА", // sr
  "NYNÍ", // cs
  "ACUM", // ro
  "MOST", // hu
}},
{Message::no_data, {
  "NO DATA", // en
  "SIN DATOS", // es
  "PAS DE DONNÉES", // fr
  "НЕТ ДАННЫХ", // ru
  "KEINE DATEN", // de
  "SEM DADOS", // pt
  "NESSUN DATO", // it
  "GEEN GEGEVENS", // nl
  "INGEN DATA", // nb
  "INGA DATA", // sv
  "EI TIETOJA", // fi
  "データなし", // ja
  "데이터 없음", // ko
  "BRAK DANYCH", // pl
  "НЕМАЄ ДАНИХ", // uk
  "VERİ YOK", // tr
  "لا توجد بيانات", // ar
  "ΧΩΡΙΣ ΔΕΔΟΜΕΝΑ", // el
  "无数据", // zh
  "بدون داده", // fa
  "НЕМА ПОДАТАКА", // sr
  "ŽÁDNÁ DATA", // cs
  "FĂRĂ DATE", // ro
  "NINCS ADAT", // hu
}},
{Message::measured, {
  "MEASURED", // en
  "MEDIDO", // es
  "MESURÉ", // fr
  "ИЗМЕРЕНО", // ru
  "GEMESSEN", // de
  "MEDIDO", // pt
  "MISURATO", // it
  "GEMETEN", // nl
  "MÅLT", // nb
  "UPPMÄTT", // sv
  "MITATTU", // fi
  "実測", // ja
  "실측", // ko
  "POMIAR", // pl
  "ВИМІРЯНО", // uk
  "ÖLÇÜLEN", // tr
  "مقيس", // ar
  "ΜΕΤΡΗΣΗ", // el
  "实测", // zh
  "اندازه‌گیری‌شده", // fa
  "ИЗМЕРЕНО", // sr
  "NAMĚŘENO", // cs
  "MĂSURAT", // ro
  "MÉRT", // hu
}},
{Message::estimated, {
  "ESTIMATED", // en
  "ESTIMADO", // es
  "ESTIMÉ", // fr
  "ОЦЕНКА", // ru
  "GESCHÄTZT", // de
  "ESTIMADO", // pt
  "STIMATO", // it
  "GESCHAT", // nl
  "ESTIMERT", // nb
  "UPPSKATTAT", // sv
  "ARVIOITU", // fi
  "推定", // ja
  "추정", // ko
  "SZACUNEK", // pl
  "ОЦІНКА", // uk
  "KESTİRİM", // tr
  "تقديري", // ar
  "ΕΚΤΙΜΗΣΗ", // el
  "估计", // zh
  "تخمینی", // fa
  "ПРОЦЕЊЕНО", // sr
  "ODHAD", // cs
  "ESTIMAT", // ro
  "BECSÜLT", // hu
}},
{Message::forecast, {
  "FORECAST", // en
  "PREDICCIÓN", // es
  "PRÉVISION", // fr
  "ПРОГНОЗ", // ru
  "VORHERSAGE", // de
  "PREVISÃO", // pt
  "PREVISIONE", // it
  "VOORSPELLING", // nl
  "PROGNOSE", // nb
  "PROGNOS", // sv
  "ENNUSTE", // fi
  "予測", // ja
  "예측", // ko
  "PROGNOZA", // pl
  "ПРОГНОЗ", // uk
  "TAHMİN", // tr
  "تنبؤ", // ar
  "ΠΡΟΒΛΕΨΗ", // el
  "预报", // zh
  "پیش‌بینی", // fa
  "ПРОГНОЗА", // sr
  "PŘEDPOVĚĎ", // cs
  "PREDICȚIE", // ro
  "ELŐREJELZÉS", // hu
}},
{Message::forecast_interpolated, {
  "FORECAST INTERPOLATED", // en
  "PREDICCIÓN INTERPOLADA", // es
  "PRÉVISION INTERPOLÉE", // fr
  "ИНТЕРПОЛИРОВАННЫЙ ПРОГНОЗ", // ru
  "VORHERSAGE INTERPOLIERT", // de
  "PREVISÃO INTERPOLADA", // pt
  "PREVISIONE INTERPOLATA", // it
  "VOORSPELLING GEÏNTERPOLEERD", // nl
  "PROGNOSE INTERPOLERT", // nb
  "PROGNOS INTERPOLERAD", // sv
  "ENNUSTE INTERPOLOITU", // fi
  "補間した予測", // ja
  "보간된 예측", // ko
  "PROGNOZA INTERPOLOWANA", // pl
  "ІНТЕРПОЛЬОВАНИЙ ПРОГНОЗ", // uk
  "ARA DEĞERLİ TAHMİN", // tr
  "تنبؤ مستكمل", // ar
  "ΠΡΟΒΛΕΨΗ ΜΕ ΠΑΡΕΜΒΟΛΗ", // el
  "插值预报", // zh
  "پیش‌بینی درون‌یابی‌شده", // fa
  "ИНТЕРПОЛИРАНА ПРОГНОЗА", // sr
  "INTERPOLOVANÁ PŘEDPOVĚĎ", // cs
  "PREDICȚIE INTERPOLATĂ", // ro
  "INTERPOLÁLT ELŐREJELZÉS", // hu
}},
{Message::no_forecast, {
  "NO FORECAST", // en
  "SIN PREDICCIÓN", // es
  "PAS DE PRÉVISION", // fr
  "НЕТ ПРОГНОЗА", // ru
  "KEINE VORHERSAGE", // de
  "SEM PREVISÃO", // pt
  "NESSUNA PREVISIONE", // it
  "GEEN VOORSPELLING", // nl
  "INGEN PROGNOSE", // nb
  "INGEN PROGNOS", // sv
  "EI ENNUSTETTA", // fi
  "予測なし", // ja
  "예측 없음", // ko
  "BRAK PROGNOZY", // pl
  "НЕМАЄ ПРОГНОЗУ", // uk
  "TAHMİN YOK", // tr
  "لا يوجد تنبؤ", // ar
  "ΧΩΡΙΣ ΠΡΟΒΛΕΨΗ", // el
  "无预报", // zh
  "بدون پیش‌بینی", // fa
  "НЕМА ПРОГНОЗЕ", // sr
  "BEZ PŘEDPOVĚDI", // cs
  "FĂRĂ PREDICȚIE", // ro
  "NINCS ELŐREJELZÉS", // hu
}},
{Message::measured_and_forecast, {
  "MEASURED / FORECAST (DASHED)", // en
  "MEDIDO / PREDICCIÓN (DISCONTINUA)", // es
  "MESURÉ / PRÉVU (TIRETS)", // fr
  "ИЗМЕРЕНО / ПРОГНОЗ (ПУНКТИР)", // ru
  "GEMESSEN / VORHERSAGE (GESTRICHELT)", // de
  "MEDIDO / PREVISTO (TRACEJADO)", // pt
  "MISURATO / PREVISTO (TRATTEGGIATO)", // it
  "GEMETEN / VOORSPELD (STREEPJES)", // nl
  "MÅLT / PROGNOSE (STIPLET)", // nb
  "UPPMÄTT / PROGNOS (STRECKAD)", // sv
  "MITATTU / ENNUSTE (KATKOVIIVA)", // fi
  "実測 / 予測 (破線)", // ja
  "실측 / 예측 (파선)", // ko
  "POMIAR / PROGNOZA (PRZERYWANA)", // pl
  "ВИМІРЯНО / ПРОГНОЗ (ПУНКТИР)", // uk
  "ÖLÇÜM / TAHMİN (KESİKLİ)", // tr
  "مقيس / تنبؤ (متقطع)", // ar
  "ΜΕΤΡΗΣΗ / ΠΡΟΒΛΕΨΗ (ΔΙΑΚΕΚ.)", // el
  "实测 / 预报 (虚线)", // zh
  "اندازه‌گیری / پیش‌بینی (خط‌چین)", // fa
  "ИЗМЕРЕНО / ПРОГНОЗА (ИСПРЕКИДАНО)", // sr
  "NAMĚŘENO / PŘEDPOVĚĎ (ČÁRKOVANĚ)", // cs
  "MĂSURAT / PREDICȚIE (ÎNTRERUPT)", // ro
  "MÉRT / ELŐREJELZETT (SZAGGATOTT)", // hu
}},
{Message::forecast_expired, {
  "FORECAST EXPIRED", // en
  "PREDICCIÓN CADUCADA", // es
  "PRÉVISION EXPIRÉE", // fr
  "ПРОГНОЗ УСТАРЕЛ", // ru
  "VORHERSAGE ABGELAUFEN", // de
  "PREVISÃO EXPIRADA", // pt
  "PREVISIONE SCADUTA", // it
  "VOORSPELLING VERLOPEN", // nl
  "PROGNOSE UTLØPT", // nb
  "PROGNOS UTGÅNGEN", // sv
  "ENNUSTE VANHENTUNUT", // fi
  "予測の期限切れ", // ja
  "예측 만료", // ko
  "PROGNOZA NIEAKTUALNA", // pl
  "ПРОГНОЗ ЗАСТАРІВ", // uk
  "TAHMİN SÜRESİ DOLDU", // tr
  "انتهت صلاحية التنبؤ", // ar
  "Η ΠΡΟΒΛΕΨΗ ΕΛΗΞΕ", // el
  "预报已过期", // zh
  "پیش‌بینی منقضی شده", // fa
  "ПРОГНОЗА ИСТЕКЛА", // sr
  "PŘEDPOVĚĎ VYPRŠELA", // cs
  "PREDICȚIE EXPIRATĂ", // ro
  "ELŐREJELZÉS LEJÁRT", // hu
}},
{Message::forecast_not_yet_valid, {
  "FORECAST NOT YET VALID", // en
  "PREDICCIÓN AÚN NO VÁLIDA", // es
  "PRÉVISION PAS ENCORE VALABLE", // fr
  "ПРОГНОЗ ЕЩЁ НЕ ДЕЙСТВУЕТ", // ru
  "VORHERSAGE NOCH NICHT GÜLTIG", // de
  "PREVISÃO AINDA NÃO VÁLIDA", // pt
  "PREVISIONE NON ANCORA VALIDA", // it
  "VOORSPELLING NOG NIET GELDIG", // nl
  "PROGNOSE IKKE GYLDIG ENNÅ", // nb
  "PROGNOS GÄLLER INTE ÄNNU", // sv
  "ENNUSTE EI VIELÄ VOIMASSA", // fi
  "予測の有効期間前", // ja
  "예측 유효 시간 전", // ko
  "PROGNOZA JESZCZE NIEWAŻNA", // pl
  "ПРОГНОЗ ЩЕ НЕ ДІЄ", // uk
  "TAHMİN HENÜZ GEÇERLİ DEĞİL", // tr
  "التنبؤ غير سار بعد", // ar
  "Η ΠΡΟΒΛΕΨΗ ΔΕΝ ΙΣΧΥΕΙ ΑΚΟΜΗ", // el
  "预报尚未生效", // zh
  "پیش‌بینی هنوز معتبر نیست", // fa
  "ПРОГНОЗА ЈОШ НЕ ВАЖИ", // sr
  "PŘEDPOVĚĎ ZATÍM NEPLATÍ", // cs
  "PREDICȚIE ÎNCĂ NEVALABILĂ", // ro
  "ELŐREJELZÉS MÉG NEM ÉRVÉNYES", // hu
}},
// Dates. {0} is the month and {1} the day.
{Message::month_and_day, {
  "{0} {1}", // en
  "{1} {0}", // es
  "{1} {0}", // fr
  "{1} {0}", // ru
  "{1}. {0}", // de
  "{1} {0}", // pt
  "{1} {0}", // it
  "{1} {0}", // nl
  "{1}. {0}", // nb
  "{1} {0}", // sv
  "{1}. {0}", // fi
  "{0}{1}日", // ja
  "{0} {1}일", // ko
  "{1} {0}", // pl
  "{1} {0}", // uk
  "{1} {0}", // tr
  "{1} {0}", // ar
  "{1} {0}", // el
  "{0}{1}日", // zh
  "{1} {0}", // fa
  "{1}. {0}", // sr
  "{1}. {0}", // cs
  "{1} {0}", // ro
  "{0} {1}.", // hu
}},
{Message::january, {
  "Jan", // en
  "ene", // es
  "janv.", // fr
  "янв.", // ru
  "Jan.", // de
  "jan.", // pt
  "gen", // it
  "jan.", // nl
  "jan.", // nb
  "jan.", // sv
  "tammik.", // fi
  "1月", // ja
  "1월", // ko
  "sty", // pl
  "січ.", // uk
  "Oca", // tr
  "يناير", // ar
  "Ιαν", // el
  "1月", // zh
  "ژانویه", // fa
  "јан.", // sr
  "led", // cs
  "ian.", // ro
  "jan.", // hu
}},
{Message::february, {
  "Feb", // en
  "feb", // es
  "févr.", // fr
  "февр.", // ru
  "Feb.", // de
  "fev.", // pt
  "feb", // it
  "feb.", // nl
  "feb.", // nb
  "feb.", // sv
  "helmik.", // fi
  "2月", // ja
  "2월", // ko
  "lut", // pl
  "лют.", // uk
  "Şub", // tr
  "فبراير", // ar
  "Φεβ", // el
  "2月", // zh
  "فوریه", // fa
  "феб.", // sr
  "úno", // cs
  "feb.", // ro
  "febr.", // hu
}},
{Message::march, {
  "Mar", // en
  "mar", // es
  "mars", // fr
  "марта", // ru
  "März", // de
  "mar.", // pt
  "mar", // it
  "mrt.", // nl
  "mars", // nb
  "mars", // sv
  "maalisk.", // fi
  "3月", // ja
  "3월", // ko
  "mar", // pl
  "бер.", // uk
  "Mar", // tr
  "مارس", // ar
  "Μαρ", // el
  "3月", // zh
  "مارس", // fa
  "мар.", // sr
  "bře", // cs
  "mar.", // ro
  "márc.", // hu
}},
{Message::april, {
  "Apr", // en
  "abr", // es
  "avr.", // fr
  "апр.", // ru
  "Apr.", // de
  "abr.", // pt
  "apr", // it
  "apr.", // nl
  "apr.", // nb
  "apr.", // sv
  "huhtik.", // fi
  "4月", // ja
  "4월", // ko
  "kwi", // pl
  "квіт.", // uk
  "Nis", // tr
  "أبريل", // ar
  "Απρ", // el
  "4月", // zh
  "آوریل", // fa
  "апр.", // sr
  "dub", // cs
  "apr.", // ro
  "ápr.", // hu
}},
{Message::may, {
  "May", // en
  "may", // es
  "mai", // fr
  "мая", // ru
  "Mai", // de
  "mai.", // pt
  "mag", // it
  "mei", // nl
  "mai", // nb
  "maj", // sv
  "toukok.", // fi
  "5月", // ja
  "5월", // ko
  "maj", // pl
  "трав.", // uk
  "May", // tr
  "مايو", // ar
  "Μαΐ", // el
  "5月", // zh
  "مه", // fa
  "мај", // sr
  "kvě", // cs
  "mai", // ro
  "máj.", // hu
}},
{Message::june, {
  "Jun", // en
  "jun", // es
  "juin", // fr
  "июн.", // ru
  "Juni", // de
  "jun.", // pt
  "giu", // it
  "jun.", // nl
  "juni", // nb
  "juni", // sv
  "kesäk.", // fi
  "6月", // ja
  "6월", // ko
  "cze", // pl
  "черв.", // uk
  "Haz", // tr
  "يونيو", // ar
  "Ιουν", // el
  "6月", // zh
  "ژوئن", // fa
  "јун", // sr
  "čvn", // cs
  "iun.", // ro
  "jún.", // hu
}},
{Message::july, {
  "Jul", // en
  "jul", // es
  "juil.", // fr
  "июл.", // ru
  "Juli", // de
  "jul.", // pt
  "lug", // it
  "jul.", // nl
  "juli", // nb
  "juli", // sv
  "heinäk.", // fi
  "7月", // ja
  "7월", // ko
  "lip", // pl
  "лип.", // uk
  "Tem", // tr
  "يوليو", // ar
  "Ιουλ", // el
  "7月", // zh
  "ژوئیه", // fa
  "јул", // sr
  "čvc", // cs
  "iul.", // ro
  "júl.", // hu
}},
{Message::august, {
  "Aug", // en
  "ago", // es
  "août", // fr
  "авг.", // ru
  "Aug.", // de
  "ago.", // pt
  "ago", // it
  "aug.", // nl
  "aug.", // nb
  "aug.", // sv
  "elok.", // fi
  "8月", // ja
  "8월", // ko
  "sie", // pl
  "серп.", // uk
  "Ağu", // tr
  "أغسطس", // ar
  "Αυγ", // el
  "8月", // zh
  "اوت", // fa
  "авг.", // sr
  "srp", // cs
  "aug.", // ro
  "aug.", // hu
}},
{Message::september, {
  "Sep", // en
  "sept", // es
  "sept.", // fr
  "сент.", // ru
  "Sept.", // de
  "set.", // pt
  "set", // it
  "sep.", // nl
  "sep.", // nb
  "sep.", // sv
  "syysk.", // fi
  "9月", // ja
  "9월", // ko
  "wrz", // pl
  "вер.", // uk
  "Eyl", // tr
  "سبتمبر", // ar
  "Σεπ", // el
  "9月", // zh
  "سپتامبر", // fa
  "сеп.", // sr
  "zář", // cs
  "sept.", // ro
  "szept.", // hu
}},
{Message::october, {
  "Oct", // en
  "oct", // es
  "oct.", // fr
  "окт.", // ru
  "Okt.", // de
  "out.", // pt
  "ott", // it
  "okt.", // nl
  "okt.", // nb
  "okt.", // sv
  "lokak.", // fi
  "10月", // ja
  "10월", // ko
  "paź", // pl
  "жовт.", // uk
  "Eki", // tr
  "أكتوبر", // ar
  "Οκτ", // el
  "10月", // zh
  "اکتبر", // fa
  "окт.", // sr
  "říj", // cs
  "oct.", // ro
  "okt.", // hu
}},
{Message::november, {
  "Nov", // en
  "nov", // es
  "nov.", // fr
  "нояб.", // ru
  "Nov.", // de
  "nov.", // pt
  "nov", // it
  "nov.", // nl
  "nov.", // nb
  "nov.", // sv
  "marrask.", // fi
  "11月", // ja
  "11월", // ko
  "lis", // pl
  "лист.", // uk
  "Kas", // tr
  "نوفمبر", // ar
  "Νοε", // el
  "11月", // zh
  "نوامبر", // fa
  "нов.", // sr
  "lis", // cs
  "nov.", // ro
  "nov.", // hu
}},
{Message::december, {
  "Dec", // en
  "dic", // es
  "déc.", // fr
  "дек.", // ru
  "Dez.", // de
  "dez.", // pt
  "dic", // it
  "dec.", // nl
  "des.", // nb
  "dec.", // sv
  "jouluk.", // fi
  "12月", // ja
  "12월", // ko
  "gru", // pl
  "груд.", // uk
  "Ara", // tr
  "ديسمبر", // ar
  "Δεκ", // el
  "12月", // zh
  "دسامبر", // fa
  "дец.", // sr
  "pro", // cs
  "dec.", // ro
  "dec.", // hu
}},
