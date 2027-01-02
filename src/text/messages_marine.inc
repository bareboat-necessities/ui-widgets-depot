// Copyright (c) 2026 Mikhail Grushinskiy

// The texts about the boat and the sea, in the order of Language. {0}, {1} and {2} stand for values.
// Water
{Message::depth, {
  "DEPTH", // en
  "PROFUNDIDAD", // es
  "PROFONDEUR", // fr
  "ГЛУБИНА", // ru
  "TIEFE", // de
  "PROFUNDIDADE", // pt
  "PROFONDITÀ", // it
  "DIEPTE", // nl
  "DYBDE", // nb
  "DJUP", // sv
  "SYVYYS", // fi
  "水深", // ja
  "수심", // ko
  "GŁĘBOKOŚĆ", // pl
  "ГЛИБИНА", // uk
  "DERİNLİK", // tr
  "العمق", // ar
  "ΒΑΘΟΣ", // el
  "水深", // zh
  "عمق", // fa
  "ДУБИНА", // sr
  "HLOUBKA", // cs
  "ADÂNCIME", // ro
  "MÉLYSÉG", // hu
}},
{Message::sea_temperature, {
  "SEA WATER TEMPERATURE", // en
  "TEMPERATURA DEL MAR", // es
  "TEMPÉRATURE DE LA MER", // fr
  "ТЕМПЕРАТУРА МОРСКОЙ ВОДЫ", // ru
  "WASSERTEMPERATUR", // de
  "TEMPERATURA DO MAR", // pt
  "TEMPERATURA DEL MARE", // it
  "ZEEWATERTEMPERATUUR", // nl
  "SJØTEMPERATUR", // nb
  "HAVSTEMPERATUR", // sv
  "MERIVEDEN LÄMPÖTILA", // fi
  "海水温", // ja
  "해수 온도", // ko
  "TEMPERATURA WODY", // pl
  "ТЕМПЕРАТУРА МОРСЬКОЇ ВОДИ", // uk
  "DENİZ SUYU SICAKLIĞI", // tr
  "درجة حرارة البحر", // ar
  "ΘΕΡΜΟΚΡΑΣΙΑ ΘΑΛΑΣΣΑΣ", // el
  "海水温度", // zh
  "دمای آب دریا", // fa
  "ТЕМПЕРАТУРА МОРА", // sr
  "TEPLOTA MOŘE", // cs
  "TEMPERATURA MĂRII", // ro
  "TENGERVÍZ-HŐMÉRSÉKLET", // hu
}},
{Message::below_transducer, {
  "BELOW TRANSDUCER", // en
  "BAJO EL TRANSDUCTOR", // es
  "SOUS LA SONDE", // fr
  "ПОД ДАТЧИКОМ", // ru
  "UNTER GEBER", // de
  "ABAIXO DO TRANSDUTOR", // pt
  "SOTTO IL TRASDUTTORE", // it
  "ONDER TRANSDUCER", // nl
  "UNDER SVINGEREN", // nb
  "UNDER GIVAREN", // sv
  "ANTURIN ALLA", // fi
  "送受波器下", // ja
  "송수파기 아래", // ko
  "POD PRZETWORNIKIEM", // pl
  "ПІД ДАТЧИКОМ", // uk
  "TRANSDUSER ALTI", // tr
  "تحت المجس", // ar
  "ΚΑΤΩ ΑΠΟ ΤΟΝ ΑΙΣΘΗΤΗΡΑ", // el
  "换能器下", // zh
  "زیر مبدل", // fa
  "ИСПОД СОНДЕ", // sr
  "POD SONDOU", // cs
  "SUB TRADUCTOR", // ro
  "JELADÓ ALATT", // hu
}},
{Message::below_keel, {
  "BELOW KEEL", // en
  "BAJO LA QUILLA", // es
  "SOUS LA QUILLE", // fr
  "ПОД КИЛЕМ", // ru
  "UNTER KIEL", // de
  "ABAIXO DA QUILHA", // pt
  "SOTTO LA CHIGLIA", // it
  "ONDER DE KIEL", // nl
  "UNDER KJØLEN", // nb
  "UNDER KÖLEN", // sv
  "KÖLIN ALLA", // fi
  "キール下", // ja
  "용골 아래", // ko
  "POD KILEM", // pl
  "ПІД КІЛЕМ", // uk
  "OMURGA ALTI", // tr
  "تحت العارضة", // ar
  "ΚΑΤΩ ΑΠΟ ΤΗΝ ΚΑΡΙΝΑ", // el
  "龙骨下", // zh
  "زیر کیل", // fa
  "ИСПОД КОБИЛИЦЕ", // sr
  "POD KÝLEM", // cs
  "SUB CHILĂ", // ro
  "TŐKESÚLY ALATT", // hu
}},
{Message::below_waterline, {
  "BELOW WATERLINE", // en
  "BAJO LA LÍNEA DE FLOTACIÓN", // es
  "SOUS LA FLOTTAISON", // fr
  "ПОД ВАТЕРЛИНИЕЙ", // ru
  "UNTER WASSERLINIE", // de
  "ABAIXO DA LINHA DE ÁGUA", // pt
  "SOTTO LA LINEA DI GALLEGGIAMENTO", // it
  "ONDER DE WATERLIJN", // nl
  "UNDER VANNLINJEN", // nb
  "UNDER VATTENLINJEN", // sv
  "VESILINJAN ALLA", // fi
  "水線下", // ja
  "수선 아래", // ko
  "POD LINIĄ WODNĄ", // pl
  "ПІД ВАТЕРЛІНІЄЮ", // uk
  "SU HATTI ALTI", // tr
  "تحت خط الماء", // ar
  "ΚΑΤΩ ΑΠΟ ΤΗΝ ΙΣΑΛΟ", // el
  "水线下", // zh
  "زیر خط آب", // fa
  "ИСПОД ВОДНЕ ЛИНИЈЕ", // sr
  "POD ČAROU PONORU", // cs
  "SUB LINIA DE PLUTIRE", // ro
  "VÍZVONAL ALATT", // hu
}},
{Message::reference_unspecified, {
  "REFERENCE UNSPECIFIED", // en
  "REFERENCIA NO ESPECIFICADA", // es
  "RÉFÉRENCE NON PRÉCISÉE", // fr
  "УРОВЕНЬ НЕ УКАЗАН", // ru
  "BEZUG NICHT ANGEGEBEN", // de
  "REFERÊNCIA NÃO ESPECIFICADA", // pt
  "RIFERIMENTO NON SPECIFICATO", // it
  "REFERENTIE NIET OPGEGEVEN", // nl
  "REFERANSE IKKE OPPGITT", // nb
  "REFERENS EJ ANGIVEN", // sv
  "VERTAILUTASO PUUTTUU", // fi
  "基準未指定", // ja
  "기준 미지정", // ko
  "NIE PODANO ODNIESIENIA", // pl
  "РІВЕНЬ НЕ ВКАЗАНО", // uk
  "REFERANS BELİRTİLMEDİ", // tr
  "المرجع غير محدد", // ar
  "ΑΓΝΩΣΤΗ ΑΝΑΦΟΡΑ", // el
  "未指定基准", // zh
  "مرجع نامشخص", // fa
  "РЕФЕРЕНЦА НИЈЕ НАВЕДЕНА", // sr
  "REFERENCE NEUVEDENA", // cs
  "REFERINȚĂ NESPECIFICATĂ", // ro
  "ISMERETLEN VISZONYÍTÁSI SZINT", // hu
}},
// Tide and current
{Message::tide_elevation, {
  "TIDE ELEVATION", // en
  "ALTURA DE MAREA", // es
  "HAUTEUR DE MARÉE", // fr
  "ВЫСОТА ПРИЛИВА", // ru
  "GEZEITENHÖHE", // de
  "ALTURA DA MARÉ", // pt
  "ALTEZZA DI MAREA", // it
  "GETIJHOOGTE", // nl
  "TIDEVANNSHØYDE", // nb
  "TIDVATTENHÖJD", // sv
  "VUOROVEDEN KORKEUS", // fi
  "潮位", // ja
  "조위", // ko
  "WYSOKOŚĆ PŁYWU", // pl
  "ВИСОТА ПРИПЛИВУ", // uk
  "GELGİT YÜKSEKLİĞİ", // tr
  "ارتفاع المد", // ar
  "ΥΨΟΣ ΠΑΛΙΡΡΟΙΑΣ", // el
  "潮位", // zh
  "ارتفاع جزر و مد", // fa
  "ВИСИНА ПЛИМЕ", // sr
  "VÝŠKA PŘÍLIVU", // cs
  "ÎNĂLȚIMEA MAREEI", // ro
  "ÁRAPÁLYMAGASSÁG", // hu
}},
{Message::tide_datum, {
  "DATUM {0}", // en
  "DATUM {0}", // es
  "RÉF. {0}", // fr
  "НУЛЬ {0}", // ru
  "BEZUG {0}", // de
  "DATUM {0}", // pt
  "DATUM {0}", // it
  "REFERENTIEVLAK {0}", // nl
  "REFERANSENIVÅ {0}", // nb
  "REFERENSNIVÅ {0}", // sv
  "VERTAILUTASO {0}", // fi
  "基準面 {0}", // ja
  "기준면 {0}", // ko
  "POZIOM {0}", // pl
  "НУЛЬ {0}", // uk
  "DATUM {0}", // tr
  "المرجع {0}", // ar
  "ΑΝΑΦΟΡΑ {0}", // el
  "基准面 {0}", // zh
  "مبنای {0}", // fa
  "НУЛА {0}", // sr
  "HLADINA {0}", // cs
  "NIVEL {0}", // ro
  "ALAPSZINT {0}", // hu
}},
{Message::high_tide, {
  "HIGH", // en
  "PLEAMAR", // es
  "PM", // fr
  "ПВ", // ru
  "HW", // de
  "PREAMAR", // pt
  "ALTA", // it
  "HW", // nl
  "FLO", // nb
  "HÖG", // sv
  "YLÄVESI", // fi
  "満潮", // ja
  "만조", // ko
  "PRZYPŁYW", // pl
  "ПВ", // uk
  "YÜKSEK", // tr
  "مد", // ar
  "ΠΛΗΜΜΗ", // el
  "高潮", // zh
  "مد", // fa
  "ПЛИМА", // sr
  "PŘÍLIV", // cs
  "FLUX", // ro
  "DAGÁLY", // hu
}},
{Message::low_tide, {
  "LOW", // en
  "BAJAMAR", // es
  "BM", // fr
  "МВ", // ru
  "NW", // de
  "BAIXA-MAR", // pt
  "BASSA", // it
  "LW", // nl
  "FJÆRE", // nb
  "LÅG", // sv
  "ALAVESI", // fi
  "干潮", // ja
  "간조", // ko
  "ODPŁYW", // pl
  "МВ", // uk
  "ALÇAK", // tr
  "جزر", // ar
  "ΡΗΧΙΑ", // el
  "低潮", // zh
  "جزر", // fa
  "ОСЕКА", // sr
  "ODLIV", // cs
  "REFLUX", // ro
  "APÁLY", // hu
}},
{Message::current, {
  "CURRENT", // en
  "CORRIENTE", // es
  "COURANT", // fr
  "ТЕЧЕНИЕ", // ru
  "STRÖMUNG", // de
  "CORRENTE", // pt
  "CORRENTE", // it
  "STROMING", // nl
  "STRØM", // nb
  "STRÖM", // sv
  "VIRTAUS", // fi
  "潮流", // ja
  "조류", // ko
  "PRĄD", // pl
  "ТЕЧІЯ", // uk
  "AKINTI", // tr
  "التيار", // ar
  "ΡΕΥΜΑ", // el
  "潮流", // zh
  "جریان آب", // fa
  "СТРУЈА", // sr
  "PROUD", // cs
  "CURENT", // ro
  "ÁRAMLÁS", // hu
}},
{Message::current_speed, {
  "CURRENT SPEED", // en
  "VELOCIDAD DE LA CORRIENTE", // es
  "VITESSE DU COURANT", // fr
  "СКОРОСТЬ ТЕЧЕНИЯ", // ru
  "STRÖMUNGSGESCHWINDIGKEIT", // de
  "VELOCIDADE DA CORRENTE", // pt
  "VELOCITÀ DELLA CORRENTE", // it
  "STROOMSNELHEID", // nl
  "STRØMHASTIGHET", // nb
  "STRÖMHASTIGHET", // sv
  "VIRTAUSNOPEUS", // fi
  "流速", // ja
  "유속", // ko
  "PRĘDKOŚĆ PRĄDU", // pl
  "ШВИДКІСТЬ ТЕЧІЇ", // uk
  "AKINTI HIZI", // tr
  "سرعة التيار", // ar
  "ΤΑΧΥΤΗΤΑ ΡΕΥΜΑΤΟΣ", // el
  "流速", // zh
  "سرعت جریان", // fa
  "БРЗИНА СТРУЈЕ", // sr
  "RYCHLOST PROUDU", // cs
  "VITEZA CURENTULUI", // ro
  "ÁRAMLÁSI SEBESSÉG", // hu
}},
{Message::current_set, {
  "CURRENT SET", // en
  "DIRECCIÓN DE LA CORRIENTE", // es
  "DIRECTION DU COURANT", // fr
  "НАПРАВЛЕНИЕ ТЕЧЕНИЯ", // ru
  "STRÖMUNGSRICHTUNG", // de
  "DIREÇÃO DA CORRENTE", // pt
  "DIREZIONE DELLA CORRENTE", // it
  "STROOMRICHTING", // nl
  "STRØMRETNING", // nb
  "STRÖMRIKTNING", // sv
  "VIRTAUSSUUNTA", // fi
  "流向", // ja
  "유향", // ko
  "KIERUNEK PRĄDU", // pl
  "НАПРЯМОК ТЕЧІЇ", // uk
  "AKINTI YÖNÜ", // tr
  "اتجاه التيار", // ar
  "ΚΑΤΕΥΘΥΝΣΗ ΡΕΥΜΑΤΟΣ", // el
  "流向", // zh
  "جهت جریان", // fa
  "СМЕР СТРУЈЕ", // sr
  "SMĚR PROUDU", // cs
  "DIRECȚIA CURENTULUI", // ro
  "ÁRAMLÁSI IRÁNY", // hu
}},
{Message::set_true, {
  "SET TRUE", // en
  "RUMBO VERDADERO", // es
  "DIRECTION VRAIE", // fr
  "ИСТИННОЕ НАПР.", // ru
  "RECHTWEISEND", // de
  "DIREÇÃO VERDADEIRA", // pt
  "DIREZIONE VERA", // it
  "WARE RICHTING", // nl
  "RETTVISENDE", // nb
  "RÄTTVISANDE", // sv
  "TOSISUUNTA", // fi
  "真方位", // ja
  "진방위", // ko
  "KIERUNEK RZECZYWISTY", // pl
  "ІСТИННИЙ НАПРЯМОК", // uk
  "GERÇEK YÖN", // tr
  "الاتجاه الحقيقي", // ar
  "ΑΛΗΘΗΣ ΚΑΤΕΥΘΥΝΣΗ", // el
  "真方位", // zh
  "جهت حقیقی", // fa
  "ПРАВИ СМЕР", // sr
  "ZEMĚPISNÝ SMĚR", // cs
  "DIRECȚIE ADEVĂRATĂ", // ro
  "VALÓDI IRÁNY", // hu
}},
{Message::set_magnetic, {
  "SET MAG", // en
  "RUMBO MAGNÉTICO", // es
  "DIRECTION MAGNÉTIQUE", // fr
  "МАГНИТНОЕ НАПР.", // ru
  "MISSWEISEND", // de
  "DIREÇÃO MAGNÉTICA", // pt
  "DIREZIONE MAGNETICA", // it
  "MAGNETISCHE RICHTING", // nl
  "MISVISENDE", // nb
  "MISSVISANDE", // sv
  "MAGNEETTINEN SUUNTA", // fi
  "磁方位", // ja
  "자방위", // ko
  "KIERUNEK MAGNETYCZNY", // pl
  "МАГНІТНИЙ НАПРЯМОК", // uk
  "MANYETİK YÖN", // tr
  "الاتجاه المغناطيسي", // ar
  "ΜΑΓΝΗΤΙΚΗ ΚΑΤΕΥΘΥΝΣΗ", // el
  "磁方位", // zh
  "جهت مغناطیسی", // fa
  "МАГНЕТНИ СМЕР", // sr
  "MAGNETICKÝ SMĚR", // cs
  "DIRECȚIE MAGNETICĂ", // ro
  "MÁGNESES IRÁNY", // hu
}},
{Message::current_readout, {
  "Speed {0}, set {1}", // en
  "Velocidad {0}, dirección {1}", // es
  "Vitesse {0}, direction {1}", // fr
  "Скорость {0}, направление {1}", // ru
  "Geschwindigkeit {0}, Richtung {1}", // de
  "Velocidade {0}, direção {1}", // pt
  "Velocità {0}, direzione {1}", // it
  "Snelheid {0}, richting {1}", // nl
  "Hastighet {0}, retning {1}", // nb
  "Hastighet {0}, riktning {1}", // sv
  "Nopeus {0}, suunta {1}", // fi
  "流速 {0}、流向 {1}", // ja
  "유속 {0}, 유향 {1}", // ko
  "Prędkość {0}, kierunek {1}", // pl
  "Швидкість {0}, напрямок {1}", // uk
  "Hız {0}, yön {1}", // tr
  "السرعة {0}، الاتجاه {1}", // ar
  "Ταχύτητα {0}, κατεύθυνση {1}", // el
  "流速 {0}，流向 {1}", // zh
  "سرعت {0}، جهت {1}", // fa
  "Брзина {0}, смер {1}", // sr
  "Rychlost {0}, směr {1}", // cs
  "Viteză {0}, direcție {1}", // ro
  "Sebesség {0}, irány {1}", // hu
}},
{Message::current_maximum, {
  "MAX", // en
  "MÁX.", // es
  "MAX", // fr
  "МАКС.", // ru
  "MAX", // de
  "MÁX.", // pt
  "MAX", // it
  "MAX", // nl
  "MAKS", // nb
  "MAX", // sv
  "MAKS", // fi
  "最大", // ja
  "최대", // ko
  "MAKS.", // pl
  "МАКС.", // uk
  "MAKS.", // tr
  "أقصى", // ar
  "ΜΕΓ.", // el
  "最大", // zh
  "بیشینه", // fa
  "МАКС.", // sr
  "MAX", // cs
  "MAX", // ro
  "MAX", // hu
}},
{Message::current_minimum, {
  "MIN", // en
  "MÍN.", // es
  "MIN", // fr
  "МИН.", // ru
  "MIN", // de
  "MÍN.", // pt
  "MIN", // it
  "MIN", // nl
  "MIN", // nb
  "MIN", // sv
  "MIN", // fi
  "最小", // ja
  "최소", // ko
  "MIN.", // pl
  "МІН.", // uk
  "MİN.", // tr
  "أدنى", // ar
  "ΕΛΑΧ.", // el
  "最小", // zh
  "کمینه", // fa
  "МИН.", // sr
  "MIN", // cs
  "MIN", // ro
  "MIN", // hu
}},
{Message::slack_water, {
  "SLACK", // en
  "ESTOA", // es
  "ÉTALE", // fr
  "СТОЯНИЕ", // ru
  "STAUWASSER", // de
  "ESTOFA", // pt
  "STANCA", // it
  "KENTERING", // nl
  "STILLE", // nb
  "STILLA", // sv
  "SEISOVA", // fi
  "憩流", // ja
  "게류", // ko
  "BEZ PRĄDU", // pl
  "СТОЯННЯ", // uk
  "DURGUN", // tr
  "سكون", // ar
  "ΣΤΑΣΙΜΟ", // el
  "憩流", // zh
  "سکون", // fa
  "МИРОВАЊЕ", // sr
  "KLID", // cs
  "ETALE", // ro
  "ÁLLÓVÍZ", // hu
}},
// The boat
{Message::port, {
  "PORT", // en
  "BABOR", // es
  "BÂBORD", // fr
  "ЛЕВЫЙ БОРТ", // ru
  "BACKBORD", // de
  "BOMBORDO", // pt
  "SINISTRA", // it
  "BAKBOORD", // nl
  "BABORD", // nb
  "BABORD", // sv
  "PAAPUURI", // fi
  "左舷", // ja
  "좌현", // ko
  "LEWA BURTA", // pl
  "ЛІВИЙ БОРТ", // uk
  "İSKELE", // tr
  "الميسرة", // ar
  "ΑΡΙΣΤΕΡΑ", // el
  "左舷", // zh
  "چپ", // fa
  "ЛЕВИ БОК", // sr
  "LEVOBOK", // cs
  "BABORD", // ro
  "BAL", // hu
}},
{Message::starboard, {
  "STBD", // en
  "ESTRIBOR", // es
  "TRIBORD", // fr
  "ПРАВЫЙ БОРТ", // ru
  "STEUERBORD", // de
  "ESTIBORDO", // pt
  "DRITTA", // it
  "STUURBOORD", // nl
  "STYRBORD", // nb
  "STYRBORD", // sv
  "TYYRPUURI", // fi
  "右舷", // ja
  "우현", // ko
  "PRAWA BURTA", // pl
  "ПРАВИЙ БОРТ", // uk
  "SANCAK", // tr
  "الميمنة", // ar
  "ΔΕΞΙΑ", // el
  "右舷", // zh
  "راست", // fa
  "ДЕСНИ БОК", // sr
  "PRAVOBOK", // cs
  "TRIBORD", // ro
  "JOBB", // hu
}},
{Message::bow, {
  "BOW", // en
  "PROA", // es
  "AVANT", // fr
  "НОС", // ru
  "BUG", // de
  "PROA", // pt
  "PRUA", // it
  "BOEG", // nl
  "BAUG", // nb
  "FÖR", // sv
  "KEULA", // fi
  "船首", // ja
  "선수", // ko
  "DZIÓB", // pl
  "НІС", // uk
  "PRUVA", // tr
  "المقدمة", // ar
  "ΠΛΩΡΗ", // el
  "船首", // zh
  "سینه", // fa
  "ПРАМАЦ", // sr
  "PŘÍĎ", // cs
  "PROVA", // ro
  "ORR", // hu
}},
{Message::stern, {
  "STERN", // en
  "POPA", // es
  "ARRIÈRE", // fr
  "КОРМА", // ru
  "HECK", // de
  "POPA", // pt
  "POPPA", // it
  "HEK", // nl
  "HEKK", // nb
  "AKTER", // sv
  "PERÄ", // fi
  "船尾", // ja
  "선미", // ko
  "RUFA", // pl
  "КОРМА", // uk
  "PUPA", // tr
  "المؤخرة", // ar
  "ΠΡΥΜΝΗ", // el
  "船尾", // zh
  "پاشنه", // fa
  "КРМА", // sr
  "ZÁĎ", // cs
  "PUPA", // ro
  "TAT", // hu
}},
{Message::rudder, {
  "RUDDER", // en
  "TIMÓN", // es
  "BARRE", // fr
  "РУЛЬ", // ru
  "RUDER", // de
  "LEME", // pt
  "TIMONE", // it
  "ROER", // nl
  "ROR", // nb
  "RODER", // sv
  "PERÄSIN", // fi
  "舵角", // ja
  "타각", // ko
  "STER", // pl
  "СТЕРНО", // uk
  "DÜMEN", // tr
  "الدفة", // ar
  "ΠΗΔΑΛΙΟ", // el
  "舵角", // zh
  "سکان", // fa
  "КОРМИЛО", // sr
  "KORMIDLO", // cs
  "CÂRMĂ", // ro
  "KORMÁNY", // hu
}},
{Message::heel, {
  "HEEL", // en
  "ESCORA", // es
  "GÎTE", // fr
  "КРЕН", // ru
  "KRÄNGUNG", // de
  "INCLINAÇÃO", // pt
  "SBANDAMENTO", // it
  "HELLING", // nl
  "KRENGNING", // nb
  "KRÄNGNING", // sv
  "KALLISTUS", // fi
  "横傾斜", // ja
  "횡경사", // ko
  "PRZECHYŁ", // pl
  "КРЕН", // uk
  "YANA YATMA", // tr
  "الميلان", // ar
  "ΚΛΙΣΗ", // el
  "横倾", // zh
  "کج‌شدگی", // fa
  "НАГИБ", // sr
  "NÁKLON", // cs
  "ÎNCLINARE", // ro
  "DŐLÉS", // hu
}},
{Message::tank_levels, {
  "TANK LEVELS", // en
  "NIVELES DE TANQUES", // es
  "NIVEAUX DES RÉSERVOIRS", // fr
  "УРОВНИ В ТАНКАХ", // ru
  "TANKFÜLLSTÄNDE", // de
  "NÍVEIS DOS TANQUES", // pt
  "LIVELLI SERBATOI", // it
  "TANKNIVEAUS", // nl
  "TANKNIVÅER", // nb
  "TANKNIVÅER", // sv
  "SÄILIÖIDEN TASOT", // fi
  "タンク残量", // ja
  "탱크 잔량", // ko
  "POZIOMY W ZBIORNIKACH", // pl
  "РІВНІ В БАКАХ", // uk
  "TANK SEVİYELERİ", // tr
  "مستويات الخزانات", // ar
  "ΣΤΑΘΜΕΣ ΔΕΞΑΜΕΝΩΝ", // el
  "储罐液位", // zh
  "سطح مخازن", // fa
  "НИВОИ У РЕЗЕРВОАРИМА", // sr
  "HLADINY V NÁDRŽÍCH", // cs
  "NIVELURI REZERVOARE", // ro
  "TARTÁLYSZINTEK", // hu
}},
{Message::no_tanks, {
  "No tanks configured", // en
  "No hay tanques configurados", // es
  "Aucun réservoir configuré", // fr
  "Танки не настроены", // ru
  "Keine Tanks eingerichtet", // de
  "Nenhum tanque configurado", // pt
  "Nessun serbatoio configurato", // it
  "Geen tanks ingesteld", // nl
  "Ingen tanker konfigurert", // nb
  "Inga tankar konfigurerade", // sv
  "Säiliöitä ei ole määritetty", // fi
  "タンク未設定", // ja
  "설정된 탱크 없음", // ko
  "Nie skonfigurowano zbiorników", // pl
  "Баки не налаштовано", // uk
  "Tank yapılandırılmadı", // tr
  "لا توجد خزانات", // ar
  "Δεν έχουν ρυθμιστεί δεξαμενές", // el
  "未配置储罐", // zh
  "مخزنی تنظیم نشده است", // fa
  "Нема подешених резервоара", // sr
  "Žádné nádrže nejsou nastaveny", // cs
  "Niciun rezervor configurat", // ro
  "Nincs beállított tartály", // hu
}},
{Message::fuel, {
  "Fuel", // en
  "Combustible", // es
  "Carburant", // fr
  "Топливо", // ru
  "Kraftstoff", // de
  "Combustível", // pt
  "Carburante", // it
  "Brandstof", // nl
  "Drivstoff", // nb
  "Bränsle", // sv
  "Polttoaine", // fi
  "燃料", // ja
  "연료", // ko
  "Paliwo", // pl
  "Паливо", // uk
  "Yakıt", // tr
  "الوقود", // ar
  "Καύσιμο", // el
  "燃油", // zh
  "سوخت", // fa
  "Гориво", // sr
  "Palivo", // cs
  "Combustibil", // ro
  "Üzemanyag", // hu
}},
{Message::fresh_water, {
  "Water", // en
  "Agua", // es
  "Eau", // fr
  "Вода", // ru
  "Wasser", // de
  "Água", // pt
  "Acqua", // it
  "Water", // nl
  "Vann", // nb
  "Vatten", // sv
  "Vesi", // fi
  "清水", // ja
  "청수", // ko
  "Woda", // pl
  "Вода", // uk
  "Su", // tr
  "الماء", // ar
  "Νερό", // el
  "淡水", // zh
  "آب", // fa
  "Вода", // sr
  "Voda", // cs
  "Apă", // ro
  "Víz", // hu
}},
{Message::grey_water, {
  "Grey", // en
  "Aguas grises", // es
  "Eaux grises", // fr
  "Серые воды", // ru
  "Grauwasser", // de
  "Águas cinzentas", // pt
  "Acque grigie", // it
  "Grijs water", // nl
  "Gråvann", // nb
  "Gråvatten", // sv
  "Harmaavesi", // fi
  "雑排水", // ja
  "잡배수", // ko
  "Szara woda", // pl
  "Сірі води", // uk
  "Gri su", // tr
  "المياه الرمادية", // ar
  "Γκρίζα νερά", // el
  "灰水", // zh
  "آب خاکستری", // fa
  "Сива вода", // sr
  "Šedá voda", // cs
  "Ape gri", // ro
  "Szürkevíz", // hu
}},
{Message::black_water, {
  "Black", // en
  "Aguas negras", // es
  "Eaux noires", // fr
  "Чёрные воды", // ru
  "Schwarzwasser", // de
  "Águas negras", // pt
  "Acque nere", // it
  "Zwart water", // nl
  "Svartvann", // nb
  "Svartvatten", // sv
  "Mustavesi", // fi
  "汚水", // ja
  "오수", // ko
  "Czarna woda", // pl
  "Чорні води", // uk
  "Siyah su", // tr
  "المياه السوداء", // ar
  "Μαύρα νερά", // el
  "黑水", // zh
  "آب سیاه", // fa
  "Црна вода", // sr
  "Černá voda", // cs
  "Ape negre", // ro
  "Feketevíz", // hu
}},
{Message::engine_rpm, {
  "ENGINE RPM", // en
  "RPM DEL MOTOR", // es
  "RÉGIME MOTEUR", // fr
  "ОБОРОТЫ ДВИГАТЕЛЯ", // ru
  "MOTORDREHZAHL", // de
  "RPM DO MOTOR", // pt
  "GIRI MOTORE", // it
  "MOTORTOERENTAL", // nl
  "MOTORTURTALL", // nb
  "MOTORVARVTAL", // sv
  "MOOTTORIN KIERROKSET", // fi
  "エンジン回転数", // ja
  "엔진 회전수", // ko
  "OBROTY SILNIKA", // pl
  "ОБЕРТИ ДВИГУНА", // uk
  "MOTOR DEVRİ", // tr
  "دورات المحرك", // ar
  "ΣΤΡΟΦΕΣ ΚΙΝΗΤΗΡΑ", // el
  "发动机转速", // zh
  "دور موتور", // fa
  "ОБРТАЈИ МОТОРА", // sr
  "OTÁČKY MOTORU", // cs
  "TURAȚIE MOTOR", // ro
  "MOTORFORDULAT", // hu
}},
{Message::rpm, {
  "rpm", // en
  "rpm", // es
  "tr/min", // fr
  "об/мин", // ru
  "U/min", // de
  "rpm", // pt
  "giri/min", // it
  "tpm", // nl
  "o/min", // nb
  "r/min", // sv
  "r/min", // fi
  "rpm", // ja
  "rpm", // ko
  "obr/min", // pl
  "об/хв", // uk
  "dev/dk", // tr
  "دورة/د", // ar
  "στρ./λεπ.", // el
  "转/分", // zh
  "دور/دقیقه", // fa
  "о/мин", // sr
  "ot/min", // cs
  "rot/min", // ro
  "ford/perc", // hu
}},
{Message::oil_pressure, {
  "OIL PRESSURE", // en
  "PRESIÓN DE ACEITE", // es
  "PRESSION D’HUILE", // fr
  "ДАВЛЕНИЕ МАСЛА", // ru
  "ÖLDRUCK", // de
  "PRESSÃO DO ÓLEO", // pt
  "PRESSIONE OLIO", // it
  "OLIEDRUK", // nl
  "OLJETRYKK", // nb
  "OLJETRYCK", // sv
  "ÖLJYNPAINE", // fi
  "油圧", // ja
  "오일 압력", // ko
  "CIŚNIENIE OLEJU", // pl
  "ТИСК ОЛИВИ", // uk
  "YAĞ BASINCI", // tr
  "ضغط الزيت", // ar
  "ΠΙΕΣΗ ΛΑΔΙΟΥ", // el
  "机油压力", // zh
  "فشار روغن", // fa
  "ПРИТИСАК УЉА", // sr
  "TLAK OLEJE", // cs
  "PRESIUNE ULEI", // ro
  "OLAJNYOMÁS", // hu
}},
{Message::engine_temperature, {
  "ENGINE TEMP", // en
  "TEMP. DEL MOTOR", // es
  "TEMP. MOTEUR", // fr
  "ТЕМП. ДВИГАТЕЛЯ", // ru
  "MOTORTEMPERATUR", // de
  "TEMP. DO MOTOR", // pt
  "TEMP. MOTORE", // it
  "MOTORTEMPERATUUR", // nl
  "MOTORTEMPERATUR", // nb
  "MOTORTEMPERATUR", // sv
  "MOOTTORIN LÄMPÖTILA", // fi
  "エンジン温度", // ja
  "엔진 온도", // ko
  "TEMP. SILNIKA", // pl
  "ТЕМП. ДВИГУНА", // uk
  "MOTOR SICAKLIĞI", // tr
  "حرارة المحرك", // ar
  "ΘΕΡΜ. ΚΙΝΗΤΗΡΑ", // el
  "发动机温度", // zh
  "دمای موتور", // fa
  "ТЕМП. МОТОРА", // sr
  "TEPLOTA MOTORU", // cs
  "TEMP. MOTOR", // ro
  "MOTORHŐMÉRSÉKLET", // hu
}},
{Message::shore_power, {
  "Shore", // en
  "Tierra", // es
  "Quai", // fr
  "Берег", // ru
  "Landstrom", // de
  "Cais", // pt
  "Banchina", // it
  "Walstroom", // nl
  "Landstrøm", // nb
  "Landström", // sv
  "Maasähkö", // fi
  "陸電", // ja
  "육전", // ko
  "Ląd", // pl
  "Берег", // uk
  "Kıyı", // tr
  "الرصيف", // ar
  "Στεριά", // el
  "岸电", // zh
  "برق ساحل", // fa
  "Обала", // sr
  "Břeh", // cs
  "Cheu", // ro
  "Parti áram", // hu
}},
{Message::power_readout, {
  "Battery {0}, solar {1}, shore {2}", // en
  "Batería {0}, solar {1}, tierra {2}", // es
  "Batterie {0}, solaire {1}, quai {2}", // fr
  "Аккумулятор {0}, солнечные панели {1}, берег {2}", // ru
  "Batterie {0}, Solar {1}, Landstrom {2}", // de
  "Bateria {0}, solar {1}, cais {2}", // pt
  "Batteria {0}, solare {1}, banchina {2}", // it
  "Accu {0}, zonnepanelen {1}, walstroom {2}", // nl
  "Batteri {0}, solceller {1}, landstrøm {2}", // nb
  "Batteri {0}, solceller {1}, landström {2}", // sv
  "Akku {0}, aurinkopaneelit {1}, maasähkö {2}", // fi
  "バッテリー {0}、太陽光 {1}、陸電 {2}", // ja
  "배터리 {0}, 태양광 {1}, 육전 {2}", // ko
  "Akumulator {0}, panele PV {1}, ląd {2}", // pl
  "Акумулятор {0}, сонячні панелі {1}, берег {2}", // uk
  "Akü {0}, güneş {1}, kıyı {2}", // tr
  "البطارية {0}، الطاقة الشمسية {1}، الرصيف {2}", // ar
  "Μπαταρία {0}, φωτοβολταϊκά {1}, στεριά {2}", // el
  "电池 {0}，太阳能 {1}，岸电 {2}", // zh
  "باتری {0}، خورشیدی {1}، برق ساحل {2}", // fa
  "Батерија {0}, соларни панели {1}, обала {2}", // sr
  "Baterie {0}, solární {1}, břeh {2}", // cs
  "Baterie {0}, solar {1}, cheu {2}", // ro
  "Akkumulátor {0}, napelem {1}, parti áram {2}", // hu
}},
// Wind
{Message::apparent_wind, {
  "APP WIND", // en
  "VIENTO APARENTE", // es
  "VENT APPARENT", // fr
  "ВЫМПЕЛЬНЫЙ ВЕТЕР", // ru
  "SCHEINBARER WIND", // de
  "VENTO APARENTE", // pt
  "VENTO APPARENTE", // it
  "SCHIJNBARE WIND", // nl
  "RELATIV VIND", // nb
  "SKENBAR VIND", // sv
  "SUHTEELLINEN TUULI", // fi
  "見かけの風", // ja
  "겉보기 바람", // ko
  "WIATR POZORNY", // pl
  "ВИМПЕЛЬНИЙ ВІТЕР", // uk
  "ZAHİRİ RÜZGAR", // tr
  "الرياح الظاهرية", // ar
  "ΦΑΙΝΟΜΕΝΟΣ ΑΝΕΜΟΣ", // el
  "视风", // zh
  "باد ظاهری", // fa
  "ПРИВИДНИ ВЕТАР", // sr
  "ZDÁNLIVÝ VÍTR", // cs
  "VÂNT APARENT", // ro
  "LÁTSZÓLAGOS SZÉL", // hu
}},
// Motion
{Message::artificial_horizon, {
  "ARTIFICIAL HORIZON", // en
  "HORIZONTE ARTIFICIAL", // es
  "HORIZON ARTIFICIEL", // fr
  "ИСКУССТВЕННЫЙ ГОРИЗОНТ", // ru
  "KÜNSTLICHER HORIZONT", // de
  "HORIZONTE ARTIFICIAL", // pt
  "ORIZZONTE ARTIFICIALE", // it
  "KUNSTMATIGE HORIZON", // nl
  "KUNSTIG HORISONT", // nb
  "KONSTGJORD HORISONT", // sv
  "KEINOHORISONTTI", // fi
  "水平儀", // ja
  "인공 수평의", // ko
  "SZTUCZNY HORYZONT", // pl
  "ШТУЧНИЙ ГОРИЗОНТ", // uk
  "YAPAY UFUK", // tr
  "الأفق الاصطناعي", // ar
  "ΤΕΧΝΗΤΟΣ ΟΡΙΖΟΝΤΑΣ", // el
  "人工地平仪", // zh
  "افق مصنوعی", // fa
  "ВЕШТАЧКИ ХОРИЗОНТ", // sr
  "UMĚLÝ HORIZONT", // cs
  "ORIZONT ARTIFICIAL", // ro
  "MŰHORIZONT", // hu
}},
{Message::attitude, {
  "ATTITUDE", // en
  "ACTITUD", // es
  "ASSIETTE", // fr
  "ПОЛОЖЕНИЕ", // ru
  "LAGE", // de
  "ATITUDE", // pt
  "ASSETTO", // it
  "STAND", // nl
  "STILLING", // nb
  "LÄGE", // sv
  "ASENTO", // fi
  "姿勢", // ja
  "자세", // ko
  "POŁOŻENIE", // pl
  "ПОЛОЖЕННЯ", // uk
  "DURUŞ", // tr
  "الوضعية", // ar
  "ΣΤΑΣΗ", // el
  "姿态", // zh
  "وضعیت", // fa
  "ПОЛОЖАЈ", // sr
  "POLOHA", // cs
  "ATITUDINE", // ro
  "HELYZET", // hu
}},
{Message::roll, {
  "ROLL", // en
  "BALANCEO", // es
  "ROULIS", // fr
  "КРЕН", // ru
  "ROLLEN", // de
  "BALANÇO", // pt
  "ROLLIO", // it
  "SLINGEREN", // nl
  "RULL", // nb
  "RULLNING", // sv
  "KEINUNTA", // fi
  "横揺れ", // ja
  "횡동요", // ko
  "KOŁYSANIE", // pl
  "КРЕН", // uk
  "YALPA", // tr
  "الميل العرضي", // ar
  "ΔΙΑΤΟΙΧΙΣΜΟΣ", // el
  "横摇", // zh
  "کجی عرضی", // fa
  "ЉУЉАЊЕ", // sr
  "KLONĚNÍ", // cs
  "RULIU", // ro
  "OLDALDŐLÉS", // hu
}},
{Message::pitch, {
  "PITCH", // en
  "CABECEO", // es
  "TANGAGE", // fr
  "ДИФФЕРЕНТ", // ru
  "STAMPFEN", // de
  "CATURRO", // pt
  "BECCHEGGIO", // it
  "STAMPEN", // nl
  "STAMP", // nb
  "STAMPNING", // sv
  "JYSKINTÄ", // fi
  "縦揺れ", // ja
  "종동요", // ko
  "KIWANIE", // pl
  "ДИФЕРЕНТ", // uk
  "BAŞ-KIÇ VURMA", // tr
  "الميل الطولي", // ar
  "ΠΡΟΝΕΥΤΑΣΜΟΣ", // el
  "纵摇", // zh
  "کجی طولی", // fa
  "ПОСРТАЊЕ", // sr
  "KLOPENÍ", // cs
  "TANGAJ", // ro
  "HOSSZDŐLÉS", // hu
}},
{Message::heave, {
  "HEAVE", // en
  "ARFADA", // es
  "PILONNEMENT", // fr
  "ВЕРТ. КАЧКА", // ru
  "TAUCHEN", // de
  "ELEVAÇÃO", // pt
  "SUSSULTO", // it
  "DOMPEN", // nl
  "HIVING", // nb
  "HÄVNING", // sv
  "KOHOILU", // fi
  "上下揺れ", // ja
  "상하동요", // ko
  "NURZANIE", // pl
  "ВЕРТ. ХИТАВИЦЯ", // uk
  "DALIP ÇIKMA", // tr
  "الحركة الرأسية", // ar
  "ΑΝΥΨΩΣΗ", // el
  "垂荡", // zh
  "حرکت عمودی", // fa
  "ПОНИРАЊЕ", // sr
  "SVISLÝ POHYB", // cs
  "RIDICARE", // ro
  "EMELKEDÉS", // hu
}},
{Message::sway, {
  "SWAY", // en
  "DESPLAZAMIENTO LATERAL", // es
  "EMBARDÉE", // fr
  "ПОПЕРЕЧНОЕ СМЕЩЕНИЕ", // ru
  "SCHWOJEN", // de
  "MOVIMENTO LATERAL", // pt
  "MOTO LATERALE", // it
  "VERZETTEN", // nl
  "SVAI", // nb
  "SIDORÖRELSE", // sv
  "SIVUTTAISLIIKE", // fi
  "左右揺れ", // ja
  "좌우동요", // ko
  "RUCH POPRZECZNY", // pl
  "ПОПЕРЕЧНЕ ЗМІЩЕННЯ", // uk
  "YANAL ÖTELENME", // tr
  "الحركة الجانبية", // ar
  "ΠΛΕΥΡΙΚΗ ΚΙΝΗΣΗ", // el
  "横荡", // zh
  "حرکت جانبی", // fa
  "ЗАНОШЕЊЕ", // sr
  "PŘÍČNÝ POHYB", // cs
  "DEPLASARE LATERALĂ", // ro
  "OLDALMOZGÁS", // hu
}},
{Message::surge, {
  "SURGE", // en
  "DESPLAZAMIENTO LONGITUDINAL", // es
  "CAVALEMENT", // fr
  "ПРОДОЛЬНОЕ СМЕЩЕНИЕ", // ru
  "WOGEN", // de
  "MOVIMENTO LONGITUDINAL", // pt
  "MOTO LONGITUDINALE", // it
  "SCHRIKKEN", // nl
  "JAG", // nb
  "LÄNGSRÖRELSE", // sv
  "PITKITTÄISLIIKE", // fi
  "前後揺れ", // ja
  "전후동요", // ko
  "RUCH WZDŁUŻNY", // pl
  "ПОЗДОВЖНЄ ЗМІЩЕННЯ", // uk
  "BOYUNA ÖTELENME", // tr
  "الحركة الطولية", // ar
  "ΔΙΑΜΗΚΗΣ ΚΙΝΗΣΗ", // el
  "纵荡", // zh
  "حرکت طولی", // fa
  "ЗАЛЕТАЊЕ", // sr
  "PODÉLNÝ POHYB", // cs
  "DEPLASARE LONGITUDINALĂ", // ro
  "HOSSZMOZGÁS", // hu
}},
{Message::yaw_continuous, {
  "YAW · CONTINUOUS", // en
  "GUIÑADA · CONTINUA", // es
  "LACET · CONTINU", // fr
  "РЫСКАНИЕ · НЕПРЕРЫВНО", // ru
  "GIEREN · KONTINUIERLICH", // de
  "GUINADA · CONTÍNUA", // pt
  "IMBARDATA · CONTINUA", // it
  "GIEREN · CONTINU", // nl
  "GIR · KONTINUERLIG", // nb
  "GIRNING · KONTINUERLIG", // sv
  "MUTKAILU · JATKUVA", // fi
  "船首揺れ · 連続", // ja
  "선수동요 · 연속", // ko
  "MYSZKOWANIE · CIĄGŁE", // pl
  "РИСКАННЯ · БЕЗПЕРЕРВНО", // uk
  "SAVRULMA · SÜREKLİ", // tr
  "الانعراج · مستمر", // ar
  "ΕΚΤΡΟΠΗ · ΣΥΝΕΧΗΣ", // el
  "艏摇 · 连续", // zh
  "انحراف سمت · پیوسته", // fa
  "ЗАОШИЈАЊЕ · НЕПРЕКИДНО", // sr
  "BOČENÍ · SPOJITĚ", // cs
  "GIRAȚIE · CONTINUĂ", // ro
  "IRÁNYLENGÉS · FOLYAMATOS", // hu
}},
{Message::attitude_readout, {
  "Roll {0}, pitch {1}, heave {2}", // en
  "Balanceo {0}, cabeceo {1}, arfada {2}", // es
  "Roulis {0}, tangage {1}, pilonnement {2}", // fr
  "Крен {0}, дифферент {1}, вертикальная качка {2}", // ru
  "Rollen {0}, Stampfen {1}, Tauchen {2}", // de
  "Balanço {0}, caturro {1}, elevação {2}", // pt
  "Rollio {0}, beccheggio {1}, sussulto {2}", // it
  "Slingeren {0}, stampen {1}, dompen {2}", // nl
  "Rull {0}, stamp {1}, hiving {2}", // nb
  "Rullning {0}, stampning {1}, hävning {2}", // sv
  "Keinunta {0}, jyskintä {1}, kohoilu {2}", // fi
  "横揺れ {0}、縦揺れ {1}、上下揺れ {2}", // ja
  "횡동요 {0}, 종동요 {1}, 상하동요 {2}", // ko
  "Kołysanie {0}, kiwanie {1}, nurzanie {2}", // pl
  "Крен {0}, диферент {1}, вертикальна хитавиця {2}", // uk
  "Yalpa {0}, baş-kıç vurma {1}, dalıp çıkma {2}", // tr
  "الميل العرضي {0}، الميل الطولي {1}، الحركة الرأسية {2}", // ar
  "Διατοιχισμός {0}, προνευτασμός {1}, ανύψωση {2}", // el
  "横摇 {0}，纵摇 {1}，垂荡 {2}", // zh
  "کجی عرضی {0}، کجی طولی {1}، حرکت عمودی {2}", // fa
  "Љуљање {0}, посртање {1}, понирање {2}", // sr
  "Klonění {0}, klopení {1}, svislý pohyb {2}", // cs
  "Ruliu {0}, tangaj {1}, ridicare {2}", // ro
  "Oldaldőlés {0}, hosszdőlés {1}, emelkedés {2}", // hu
}},
{Message::rate_of_turn, {
  "RATE OF TURN", // en
  "VELOCIDAD DE GIRO", // es
  "TAUX DE GIRATION", // fr
  "СКОРОСТЬ ПОВОРОТА", // ru
  "WENDEGESCHWINDIGKEIT", // de
  "VELOCIDADE DE GUINADA", // pt
  "VELOCITÀ DI ACCOSTATA", // it
  "DRAAISNELHEID", // nl
  "DREIEHASTIGHET", // nb
  "GIRHASTIGHET", // sv
  "KÄÄNTYMISNOPEUS", // fi
  "回頭角速度", // ja
  "회두각속도", // ko
  "PRĘDKOŚĆ ZWROTU", // pl
  "ШВИДКІСТЬ ПОВОРОТУ", // uk
  "DÖNÜŞ HIZI", // tr
  "معدل الدوران", // ar
  "ΡΥΘΜΟΣ ΣΤΡΟΦΗΣ", // el
  "转向速率", // zh
  "نرخ چرخش", // fa
  "БРЗИНА ОКРЕТА", // sr
  "RYCHLOST OTÁČENÍ", // cs
  "VITEZA DE GIRAȚIE", // ro
  "FORDULÁSI SEBESSÉG", // hu
}},
{Message::turning_port, {
  "TURNING PORT", // en
  "VIRANDO A BABOR", // es
  "GIRATION À BÂBORD", // fr
  "ПОВОРОТ ВЛЕВО", // ru
  "DREHT NACH BACKBORD", // de
  "GUINANDO A BOMBORDO", // pt
  "ACCOSTA A SINISTRA", // it
  "DRAAIT NAAR BAKBOORD", // nl
  "SVINGER MOT BABORD", // nb
  "GIRAR BABORD", // sv
  "KÄÄNTYY PAAPUURIIN", // fi
  "左回頭", // ja
  "좌회두 중", // ko
  "SKRĘT W LEWO", // pl
  "ПОВОРОТ ЛІВОРУЧ", // uk
  "İSKELEYE DÖNÜYOR", // tr
  "دوران إلى اليسار", // ar
  "ΣΤΡΟΦΗ ΑΡΙΣΤΕΡΑ", // el
  "左转", // zh
  "چرخش به چپ", // fa
  "ОКРЕТ УЛЕВО", // sr
  "OTÁČENÍ VLEVO", // cs
  "GIRAȚIE LA BABORD", // ro
  "FORDUL BALRA", // hu
}},
{Message::turning_starboard, {
  "TURNING STBD", // en
  "VIRANDO A ESTRIBOR", // es
  "GIRATION À TRIBORD", // fr
  "ПОВОРОТ ВПРАВО", // ru
  "DREHT NACH STEUERBORD", // de
  "GUINANDO A ESTIBORDO", // pt
  "ACCOSTA A DRITTA", // it
  "DRAAIT NAAR STUURBOORD", // nl
  "SVINGER MOT STYRBORD", // nb
  "GIRAR STYRBORD", // sv
  "KÄÄNTYY TYYRPUURIIN", // fi
  "右回頭", // ja
  "우회두 중", // ko
  "SKRĘT W PRAWO", // pl
  "ПОВОРОТ ПРАВОРУЧ", // uk
  "SANCAĞA DÖNÜYOR", // tr
  "دوران إلى اليمين", // ar
  "ΣΤΡΟΦΗ ΔΕΞΙΑ", // el
  "右转", // zh
  "چرخش به راست", // fa
  "ОКРЕТ УДЕСНО", // sr
  "OTÁČENÍ VPRAVO", // cs
  "GIRAȚIE LA TRIBORD", // ro
  "FORDUL JOBBRA", // hu
}},
{Message::steady, {
  "STEADY", // en
  "RUMBO ESTABLE", // es
  "STABLE", // fr
  "БЕЗ ПОВОРОТА", // ru
  "STETIG", // de
  "ESTÁVEL", // pt
  "STABILE", // it
  "STABIEL", // nl
  "STØ", // nb
  "STADIGT", // sv
  "VAKAA", // fi
  "安定", // ja
  "안정", // ko
  "STABILNIE", // pl
  "СТАБІЛЬНО", // uk
  "SABİT", // tr
  "ثابت", // ar
  "ΣΤΑΘΕΡΗ ΠΟΡΕΙΑ", // el
  "稳定", // zh
  "ثابت", // fa
  "СТАБИЛНО", // sr
  "STABILNÍ", // cs
  "STABIL", // ro
  "STABIL", // hu
}},
// Waves
{Message::wave_direction, {
  "WAVE DIRECTION", // en
  "DIRECCIÓN DE LAS OLAS", // es
  "DIRECTION DES VAGUES", // fr
  "НАПРАВЛЕНИЕ ВОЛН", // ru
  "WELLENRICHTUNG", // de
  "DIREÇÃO DAS ONDAS", // pt
  "DIREZIONE DELLE ONDE", // it
  "GOLFRICHTING", // nl
  "BØLGERETNING", // nb
  "VÅGRIKTNING", // sv
  "AALTOJEN SUUNTA", // fi
  "波向", // ja
  "파향", // ko
  "KIERUNEK FAL", // pl
  "НАПРЯМОК ХВИЛЬ", // uk
  "DALGA YÖNÜ", // tr
  "اتجاه الأمواج", // ar
  "ΚΑΤΕΥΘΥΝΣΗ ΚΥΜΑΤΩΝ", // el
  "浪向", // zh
  "جهت موج", // fa
  "СМЕР ТАЛАСА", // sr
  "SMĚR VLN", // cs
  "DIRECȚIA VALURILOR", // ro
  "HULLÁMIRÁNY", // hu
}},
{Message::relative_bearing, {
  "{0}° REL", // en
  "{0}° REL.", // es
  "{0}° REL.", // fr
  "{0}° ОТН.", // ru
  "{0}° REL.", // de
  "{0}° REL.", // pt
  "{0}° REL.", // it
  "{0}° REL.", // nl
  "{0}° REL.", // nb
  "{0}° REL.", // sv
  "{0}° SUHT.", // fi
  "相対 {0}°", // ja
  "상대 {0}°", // ko
  "{0}° WZGL.", // pl
  "{0}° ВІДН.", // uk
  "{0}° GÖR.", // tr
  "{0}° نسبي", // ar
  "{0}° ΣΧΕΤ.", // el
  "相对 {0}°", // zh
  "{0}° نسبی", // fa
  "{0}° РЕЛ.", // sr
  "{0}° REL.", // cs
  "{0}° REL.", // ro
  "{0}° REL.", // hu
}},
{Message::from_bow, {
  "FROM BOW", // en
  "POR LA PROA", // es
  "DE L’AVANT", // fr
  "С НОСА", // ru
  "VON VORN", // de
  "PELA PROA", // pt
  "DA PRUA", // it
  "VAN VOREN", // nl
  "FORFRA", // nb
  "FÖRIFRÅN", // sv
  "KEULASTA", // fi
  "船首から", // ja
  "선수에서", // ko
  "OD DZIOBU", // pl
  "З НОСА", // uk
  "PRUVADAN", // tr
  "من المقدمة", // ar
  "ΑΠΟ ΠΛΩΡΗ", // el
  "来自船首", // zh
  "از سینه", // fa
  "С ПРАМЦА", // sr
  "OD PŘÍDĚ", // cs
  "DIN PROVA", // ro
  "ORR FELŐL", // hu
}},
{Message::from_starboard_bow, {
  "FROM STBD BOW", // en
  "POR LA AMURA DE ESTRIBOR", // es
  "DU TRIBORD AVANT", // fr
  "С ПРАВОЙ СКУЛЫ", // ru
  "VON STB VORN", // de
  "PELA AMURA DE ESTIBORDO", // pt
  "DAL MASCONE DI DRITTA", // it
  "VAN SB VOOR", // nl
  "FRA STB BAUG", // nb
  "FRÅN SB BOG", // sv
  "TYYRPUURIN KEULASTA", // fi
  "右舷船首から", // ja
  "우현 선수에서", // ko
  "OD PRAWEGO DZIOBU", // pl
  "З ПРАВОЇ ВИЛИЦІ", // uk
  "SANCAK BAŞ OMUZLUKTAN", // tr
  "من يمين المقدمة", // ar
  "ΑΠΟ ΔΕΞΙΑ ΜΑΣΚΑ", // el
  "来自右舷船首", // zh
  "از راست سینه", // fa
  "С ДЕСНОГ ПРАМЦА", // sr
  "Z PRAVÉ PŘÍDĚ", // cs
  "DIN PROVA TRIBORD", // ro
  "JOBB ORR FELŐL", // hu
}},
{Message::from_starboard_beam, {
  "FROM STBD BEAM", // en
  "POR EL TRAVÉS DE ESTRIBOR", // es
  "DU TRAVERS TRIBORD", // fr
  "С ПРАВОГО ТРАВЕРЗА", // ru
  "VON STB QUERAB", // de
  "PELO TRAVÉS DE ESTIBORDO", // pt
  "DAL TRAVERSO DI DRITTA", // it
  "VAN SB DWARS", // nl
  "TVERS FRA STB", // nb
  "TVÄRS FRÅN SB", // sv
  "TYYRPUURIN SIVULTA", // fi
  "右舷正横から", // ja
  "우현 정횡에서", // ko
  "OD PRAWEJ BURTY", // pl
  "З ПРАВОГО ТРАВЕРЗУ", // uk
  "SANCAK BORDADAN", // tr
  "من الميمنة", // ar
  "ΑΠΟ ΔΕΞΙΑ ΠΛΕΥΡΑ", // el
  "来自右舷正横", // zh
  "از پهلوی راست", // fa
  "С ДЕСНОГ БОКА", // sr
  "Z PRAVOBOKU", // cs
  "DIN TRAVERS TRIBORD", // ro
  "JOBB OLDAL FELŐL", // hu
}},
{Message::from_starboard_quarter, {
  "FROM STBD QUARTER", // en
  "POR LA ALETA DE ESTRIBOR", // es
  "DU TRIBORD ARRIÈRE", // fr
  "С ПРАВОЙ РАКОВИНЫ", // ru
  "VON STB ACHTERN", // de
  "PELA ALHETA DE ESTIBORDO", // pt
  "DAL GIARDINETTO DI DRITTA", // it
  "VAN SB ACHTER", // nl
  "FRA STB LÅRING", // nb
  "FRÅN SB LÅRING", // sv
  "TYYRPUURIN PERÄSTÄ", // fi
  "右舷船尾から", // ja
  "우현 선미에서", // ko
  "OD PRAWEJ RUFY", // pl
  "З ПРАВОЇ РАКОВИНИ", // uk
  "SANCAK KIÇ OMUZLUKTAN", // tr
  "من يمين المؤخرة", // ar
  "ΑΠΟ ΔΕΞΙΟ ΓΟΦΟ", // el
  "来自右舷船尾", // zh
  "از راست پاشنه", // fa
  "С ДЕСНЕ КРМЕ", // sr
  "Z PRAVÉ ZÁDI", // cs
  "DIN PUPA TRIBORD", // ro
  "JOBB TAT FELŐL", // hu
}},
{Message::from_stern, {
  "FROM STERN", // en
  "POR LA POPA", // es
  "DE L’ARRIÈRE", // fr
  "С КОРМЫ", // ru
  "VON ACHTERN", // de
  "PELA POPA", // pt
  "DA POPPA", // it
  "VAN ACHTEREN", // nl
  "AKTENFRA", // nb
  "AKTERIFRÅN", // sv
  "PERÄSTÄ", // fi
  "船尾から", // ja
  "선미에서", // ko
  "OD RUFY", // pl
  "З КОРМИ", // uk
  "PUPADAN", // tr
  "من المؤخرة", // ar
  "ΑΠΟ ΠΡΥΜΝΗ", // el
  "来自船尾", // zh
  "از پاشنه", // fa
  "С КРМЕ", // sr
  "OD ZÁDI", // cs
  "DIN PUPA", // ro
  "TAT FELŐL", // hu
}},
{Message::from_port_quarter, {
  "FROM PORT QUARTER", // en
  "POR LA ALETA DE BABOR", // es
  "DU BÂBORD ARRIÈRE", // fr
  "С ЛЕВОЙ РАКОВИНЫ", // ru
  "VON BB ACHTERN", // de
  "PELA ALHETA DE BOMBORDO", // pt
  "DAL GIARDINETTO DI SINISTRA", // it
  "VAN BB ACHTER", // nl
  "FRA BB LÅRING", // nb
  "FRÅN BB LÅRING", // sv
  "PAAPUURIN PERÄSTÄ", // fi
  "左舷船尾から", // ja
  "좌현 선미에서", // ko
  "OD LEWEJ RUFY", // pl
  "З ЛІВОЇ РАКОВИНИ", // uk
  "İSKELE KIÇ OMUZLUKTAN", // tr
  "من يسار المؤخرة", // ar
  "ΑΠΟ ΑΡΙΣΤΕΡΟ ΓΟΦΟ", // el
  "来自左舷船尾", // zh
  "از چپ پاشنه", // fa
  "С ЛЕВЕ КРМЕ", // sr
  "Z LEVÉ ZÁDI", // cs
  "DIN PUPA BABORD", // ro
  "BAL TAT FELŐL", // hu
}},
{Message::from_port_beam, {
  "FROM PORT BEAM", // en
  "POR EL TRAVÉS DE BABOR", // es
  "DU TRAVERS BÂBORD", // fr
  "С ЛЕВОГО ТРАВЕРЗА", // ru
  "VON BB QUERAB", // de
  "PELO TRAVÉS DE BOMBORDO", // pt
  "DAL TRAVERSO DI SINISTRA", // it
  "VAN BB DWARS", // nl
  "TVERS FRA BB", // nb
  "TVÄRS FRÅN BB", // sv
  "PAAPUURIN SIVULTA", // fi
  "左舷正横から", // ja
  "좌현 정횡에서", // ko
  "OD LEWEJ BURTY", // pl
  "З ЛІВОГО ТРАВЕРЗУ", // uk
  "İSKELE BORDADAN", // tr
  "من الميسرة", // ar
  "ΑΠΟ ΑΡΙΣΤΕΡΗ ΠΛΕΥΡΑ", // el
  "来自左舷正横", // zh
  "از پهلوی چپ", // fa
  "С ЛЕВОГ БОКА", // sr
  "Z LEVOBOKU", // cs
  "DIN TRAVERS BABORD", // ro
  "BAL OLDAL FELŐL", // hu
}},
{Message::from_port_bow, {
  "FROM PORT BOW", // en
  "POR LA AMURA DE BABOR", // es
  "DU BÂBORD AVANT", // fr
  "С ЛЕВОЙ СКУЛЫ", // ru
  "VON BB VORN", // de
  "PELA AMURA DE BOMBORDO", // pt
  "DAL MASCONE DI SINISTRA", // it
  "VAN BB VOOR", // nl
  "FRA BB BAUG", // nb
  "FRÅN BB BOG", // sv
  "PAAPUURIN KEULASTA", // fi
  "左舷船首から", // ja
  "좌현 선수에서", // ko
  "OD LEWEGO DZIOBU", // pl
  "З ЛІВОЇ ВИЛИЦІ", // uk
  "İSKELE BAŞ OMUZLUKTAN", // tr
  "من يسار المقدمة", // ar
  "ΑΠΟ ΑΡΙΣΤΕΡΗ ΜΑΣΚΑ", // el
  "来自左舷船首", // zh
  "از چپ سینه", // fa
  "С ЛЕВОГ ПРАМЦА", // sr
  "Z LEVÉ PŘÍDĚ", // cs
  "DIN PROVA BABORD", // ro
  "BAL ORR FELŐL", // hu
}},
