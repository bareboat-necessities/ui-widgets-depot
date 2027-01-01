// Copyright (c) 2026 Mikhail Grushinskiy

// Every text the instruments show, in the order of Language. {0}, {1} and {2} stand for values.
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
// Weather and water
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
// Current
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
// Heading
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
// Charts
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
