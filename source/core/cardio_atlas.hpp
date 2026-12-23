#pragma once

#include "ecg_models.hpp"

#include <array>
#include <cstddef>

namespace ekg3ds {

enum class AtlasGroup : uint8_t {
    EcgBasics   = 0,
    Anatomy     = 1,
    Circulation = 2,
    Drugs       = 3
};

enum class AtlasVisual : uint8_t {
    EcgSingle     = 0,
    Ecg12Lead     = 1,
    ActionPot     = 2,
    WiggersCycle  = 3,
    BpWave        = 4,
    PhonoValve    = 5, // Live ECG + S1/S2 + Murmur Phonocardiogram!
    ElectrodeMap  = 6  // Live Chest Electrode Placement Visual!
};

struct AtlasTopic {
    AtlasGroup  group;
    const char* badge;
    const char* title;
    const char* subtitle;
    AtlasVisual visual;
    uint16_t    demo_pattern_id;
    MurmurType  demo_murmur;
    uint8_t     point_count;
    const char* points[6];
};

inline constexpr size_t kAtlasTopicCount = 39;

inline constexpr std::array<AtlasTopic, kAtlasTopicCount> kAtlasTopics = {{
    // ==================== A. EKG & MEKANİZMA (13 Modül) ====================
    {
        AtlasGroup::EcgBasics, "FAZ 0-4", "Aksiyon Potansiyeli & İyon Kanalları", "QRS, ST ve T dalgalarının hücresel temeli",
        AtlasVisual::ActionPot, 1, MurmurType::Normal, 6,
        {
            "Faz 0 (Hızlı Depolarizasyon): Voltaj kapılı Na+ kanalları açılır -> QRS kompleksi!",
            "Faz 1 (Erken Repolarizasyon): Na+ kapanır, geçici Ito K+ dışa çıkar -> J noktası.",
            "Faz 2 (Plato): L-tipi Ca++ girişi = K+ çıkışı -> İzoelektrik ST segmenti ve kasılma.",
            "Faz 3 (Hızlı Repolarizasyon): Ca++ kapanır, IKr/IKs K+ çıkışı artar -> T dalgası!",
            "Faz 4 (İstirahat): K+ (IK1) ve Na+/K+-ATPaz membranı -90 mV'ta tutar.",
            "Pacemaker (SA/AV): Hızlı Na+ yoktur; Faz 4 If (funny) akımı + Faz 0 Ca++ ile ateşler."
        }
    },
    {
        AtlasGroup::EcgBasics, "İLETİ", "İleti Sistemi & Otomatisite Hiyerarşisi", "SA düğümden Purkinje liflerine fizyolojik hızlar",
        AtlasVisual::EcgSingle, 1, MurmurType::Normal, 5,
        {
            "SA Düğümü (60-100/dk): Birincil pil (Sağ atriyum üst duvarı, %60 RCA besler).",
            "AV Düğümü (40-60/dk): Fizyolojik gecikme (~100 ms) ile ventrikül dolumunu sağlar -> PR.",
            "His Demeti -> Sağ Dal + Sol Dal (Anterior & Posterior Fasikül) -> Purkinje (20-40/dk).",
            "Overdrive Süpresyonu: En hızlı odak alttakileri baskılar; üstteki durursa alttaki devralır.",
            "İnfranodal (Purkinje) kaçış ritmi yavaştır (<40/dk), geniş QRS'lidir ve güvenilmezdir!"
        }
    },
    {
        AtlasGroup::EcgBasics, "VEKTÖR", "Dipol, Vektör & Einthoven Mantığı", "Pozitif ve negatif dalgalar neden oluşur?",
        AtlasVisual::Ecg12Lead, 1, MurmurType::Normal, 5,
        {
            "Depolarizasyon elektroda DOĞRU geliyorsa POZİTİF (yukarı), uzaklaşıyorsa NEGATİF çizilir.",
            "Einthoven Yasası: DII = DI + DIII; kalbin ana vektörü sola-aşağı (+60°) yönelir.",
            "aVR sağ omuzdan (-150°) baktığı için normal sinüste P, QRS ve T her zaman NEGATİFTİR!",
            "Prekordiyal R Progresyonu: V1'de rS (küçük R, derin S) -> V3-V4 geçiş (R=S) -> V5-V6 qR.",
            "Septal depolarizasyon soldan sağa başlar: V1'de küçük r, V5-V6'da fizyolojik küçük q."
        }
    },
    {
        AtlasGroup::EcgBasics, "PROBLAR", "EKG Elektrot Yerleşimi & Renk Kodları", "IEC/AHA renkleri · V1-V6 · V4R · V7-V9 · Tuzaklar",
        AtlasVisual::ElectrodeMap, 73, MurmurType::Normal, 6,
        {
            "IEC (Avrupa/TR) Ekstremite: Kırmızı=Sağ Kol (RA), Sarı=Sol Kol (LA), Yeşil=Sol Bacak (LL), Siyah=Sağ Bacak.",
            "AHA (ABD) Karşılığı: Beyaz=RA, Siyah=LA, Kırmızı=LL, Yeşil=RL (Nötr/Toprak).",
            "Göğüs (Louis Açısı = 2. İKA'dan say!): V1=4. İKA sağ sternal, V2=4. İKA sol sternal, V4=5. İKA midklaviküler.",
            "V3=V2 ile V4 tam ortası; V5=V4 hizası ön aksiller; V6=V4 hizası orta aksiller hat.",
            "Özel: İnferior MI'da Sağ EKG (V4R=sağ 5. İKA midklaviküler); Posteriyor MI'da V7-V8-V9 (sırt 5. İKA)!",
            "Tuzak: V1-V2 çok yukarı (2. İKA) takılırsa yalancı Brugada/rSr'; RA-LA tersse DI(-) aVR(+) olur!"
        }
    },
    {
        AtlasGroup::EcgBasics, "ARİTMİ", "Aritmi Mekanizmaları (3 Temel Yol)", "Artmış Otomatisite · Tetiklenmiş · Re-entry",
        AtlasVisual::EcgSingle, 13, MurmurType::Normal, 5,
        {
            "1. Artmış Otomatisite: Sempatik/iskemi/hipokalemi ile Faz 4 eğimi dikleşir (ST, MAT, AIVR).",
            "2. Tetiklenmiş Aktivite — EAD (Faz 2-3): Uzun QT'de gelişir -> Torsades de Pointes!",
            "   Tetiklenmiş Aktivite — DAD (Faz 4): Hücre içi Ca++ yükü -> Digoksin toksisitesi VES/AT.",
            "3. Re-entry (En Sık!): 2 farklı yol + tek yönlü blok + yavaş iletim bölgesi gerekir.",
            "Re-entry Örnekleri: AVNRT, AVRT (WPW), Atriyal Flatter ve skar çevresi Monomorfik VT."
        }
    },
    {
        AtlasGroup::EcgBasics, "ADIM 1-7", "7 Adımda Sistematik EKG Okuma", "Hiçbir kritik bulguyu kaçırmayan klinik akış",
        AtlasVisual::EcgSingle, 1, MurmurType::Normal, 5,
        {
            "1. Kalibrasyon & Kalite: 25 mm/sn, 10 mm/mV ve aVR negatifliği (kablo ters mi, 5 mm/mV yarım mı?).",
            "2. Hız ve Ritim: 60-100/dk mı? Düzenli mi? Her QRS öncesi P, her P sonrası QRS var mı?",
            "3. Aks & Rotasyon: DI (+) ve aVF (+) ise Normal Aks (-30°..+90°); V3-V4 geçiş zonu normal mi?",
            "4. Aralıklar: PR (120-200 ms), QRS (<120 ms), QTc (<450 ms E / <460 ms K).",
            "5. Morfoloji & ST-T: Patolojik Q, LVH/RVH, ST sapması, T/U, cihaz yorumuna güvenme & eski EKG kıyasla!"
        }
    },
    {
        AtlasGroup::EcgBasics, "KAĞIT", "Kağıt, Kalibrasyon Tuzakları & Hız", "0.04 sn · 0.1 mV · 300 kuralı · 5 mm/mV tuzağı",
        AtlasVisual::EcgSingle, 1, MurmurType::Normal, 6,
        {
            "Yatay (25 mm/sn): 1 küçük kare = 0.04 sn (40 ms); 1 büyük kare = 0.20 sn (200 ms).",
            "Dikey (10 mm/mV): 1 küçük kare = 0.1 mV; 1 büyük kare = 0.5 mV; kalibrasyon kutusu 10 mm!",
            "Düzenli Hız: 300 / büyük kare (300-150-100-75-60-50) veya 1500 / küçük kare.",
            "Düzensiz Hız (AF): 6 saniyedeki (30 büyük kare) QRS sayısı × 10.",
            "Kalibrasyon Tuzağı: Göğüs derivasyonları 5 mm/mV (yarım genlik) çekilirse LVH/HKMP gizlenir!",
            "50 mm/sn hızda her kare 20 ms olur -> normal sinüs bradikardi gibi görünür; mutlaka alt yazıya bak!"
        }
    },
    {
        AtlasGroup::EcgBasics, "ROTASYON", "Aks, Prekordiyal Geçiş Zonu & Rotasyon", "Frontal eksen + horizontal saat yönü rotasyonu",
        AtlasVisual::Ecg12Lead, 31, MurmurType::Normal, 5,
        {
            "Frontal Normal Aks (-30°..+90°): DI (+) ve aVF (+). Sol Aks: DI(+) aVF(-) DII(-); Sağ Aks: DI(-) aVF(+).",
            "Horizontal Geçiş Zonu: Normalde V3-V4'te R dalgası S dalgasına eşit olur (R ~ S).",
            "Saat Yönüne Rotasyon (Geç Geçiş — V5-V6): KOAH, kor pulmonale, PE veya eski anterior MI!",
            "Saat Yönünün Tersine Rotasyon (Erken Geçiş — V1-V2): Posteriyor MI, RVH, WPW veya normal varyant.",
            "Zayıf R Progresyonu (V3'te R ≤3 mm): Anterior MI skarı, LBBB, LVH, KOAH veya yanlış V elektrodu!"
        }
    },
    {
        AtlasGroup::EcgBasics, "ARALIK", "Dalgalar ve Normal Sınır Değerler", "P · PR · QRS · ST · T · QTc · U",
        AtlasVisual::EcgSingle, 52, MurmurType::Normal, 6,
        {
            "P Dalgası: <120 ms, yükseklik <2.5 mm (DII). Geniş/M=LAE; Sivri >2.5mm=RAE.",
            "PR Aralığı: 120-200 ms (3-5 kk). <120 ms = WPW/Kavşak; >200 ms = 1. derece AV blok.",
            "QRS Süresi: <120 ms (<3 kk). ≥120 ms = RBBB, LBBB, WPW, hiperkalemi, TCA veya VT.",
            "Patolojik Q: Süre ≥40 ms (1 kk) veya R'nin >%25'i (sadece DIII'te izole Q normal olabilir!).",
            "ST Segmenti: PR segmenti referans hattıdır; J noktasında ≥1 mm (V2-V3 ≥2 mm) elevasyon anlamlıdır.",
            "QTc (Bazett): <450 ms (E), <460 ms (K). >500 ms = TdP riski; ≤330 ms = Kısa QT sendromu!"
        }
    },
    {
        AtlasGroup::EcgBasics, "KORONER", "12 Derivasyon & Koroner Duvar Haritası", "Hangi derivasyon hangi damara bakar?",
        AtlasVisual::Ecg12Lead, 35, MurmurType::Normal, 5,
        {
            "Septal (V1-V2) & Anterior (V3-V4) -> LAD (Sol Ön İnen Arter). Resiprokal: II-III-aVF.",
            "İnferior (II, III, aVF) -> RCA (%80) veya LCx (%20). Resiprokal: DI ve aVL!",
            "Lateral (I, aVL, V5, V6) -> LCx / Diagonal dal. Resiprokal: DIII ve aVF.",
            "Posteriyor (V7-V9 ST↑) -> V1-V3'te ayna görüntü (ST↓ + yüksek R + dik T) verir!",
            "Sağ Ventrikül (V4R ST↑) -> İnferior STEMI + DIII>DII + V1 ST↑ varsa mutlaka V4R çek!"
        }
    },
    {
        AtlasGroup::EcgBasics, "İSKEMİ", "İskemi, Hasar ve Nekroz Fizyolojisi", "ST elevasyonu ve Q dalgası nasıl evrimleşir?",
        AtlasVisual::Ecg12Lead, 34, MurmurType::Normal, 6,
        {
            "Subendokardiyal İskemi (Kısmi tıkanma): Yaralanma vektörü içe (aVR'ye) döner -> ST depresyonu.",
            "Transmural Hasar (Tam tıkanma): K-ATP açılır, diyastolik bazal hat çöker -> ST elevasyonu!",
            "Dakikalar: Dev geniş tabanlı Hiperakut T dalgaları -> ardından konveks ST elevasyonu.",
            "Saatler (6-24 sa): Patolojik Q dalgası gelişir, R yüksekliği azalır, T negatifleşmeye başlar.",
            "Günler-Haftalar: ST izoelektrik hatta döner, derin simetrik T negatifliği ve kalıcı Q kalır.",
            "Haftalar sonra ST↑ hâlâ sürüyorsa Sol Ventrikül Anevrizması düşün!"
        }
    },
    {
        AtlasGroup::EcgBasics, "BRUGADA4", "Geniş QRS Taşikardi: Brugada & Vereckei", "VT ile SVT+Aberan ayrımının klinik algoritması",
        AtlasVisual::EcgSingle, 18, MurmurType::Normal, 6,
        {
            "Altın Kural: Geniş QRS (>120 ms) düzenli taşikardi %80 VT'dir — şüphede VT gibi tedavi et!",
            "Brugada 1: V1-V6'nın hiçbirinde RS kompleksi yoksa (tam pozitif/negatif konkordans) -> VT!",
            "Brugada 2: Herhangi bir prekordiyalde R başlangıcı -> S dibi >100 ms ise -> VT!",
            "Brugada 3: AV Disosiyasyon (bağımsız P, yakalama veya füzyon vurusu) varsa -> %100 VT!",
            "Vereckei (aVR): aVR'de başlangıç dominant R dalgası veya ilk Q/R >40 ms ise -> VT!",
            "Klinik İpucu: Geçirilmiş MI veya KKY öyküsü varsa geniş QRS taşikardi >%95 VT'dir."
        }
    },
    {
        AtlasGroup::EcgBasics, "ACİL!", "Kırmızı Bayraklar & STEMI Eşdeğerleri", "Atlanmaması gereken hayat kurtarıcı paternler",
        AtlasVisual::Ecg12Lead, 40, MurmurType::Normal, 6,
        {
            "STEMI Eşdeğerleri: Posteriyor MI, Wellens (LAD), de Winter T, Sgarbossa (LBBB+MI), LMCA aVR↑.",
            "Geniş Düzensiz Taşikardi: AF + WPW -> Adenozin/Verapamil/Digoksin YASAK (VF tetikler!).",
            "Hiperkalemi: Sivri T -> PR/QRS uzama -> Sine-Wave (Önce IV Ca Glukonat!).",
            "TCA Toksisitesi: Sinüs taş. + QRS >100 ms + aVR R >3 mm -> IV NaHCO3!",
            "Serebral T (Dev derin T↓ + uzun QT + bradikardi) -> Önce Beyin BT, antikoagülan VERME!",
            "Mobitz II / Tam Blok (Pacing) · Torsades (IV MgSO4 2g) · VF (Derhal KPR + Defibrilasyon)!"
        }
    },

    // ==================== B. ANATOMİ, KALP SESLERİ & KAPAKLAR (14 Modül) ====================
    {
        AtlasGroup::Anatomy, "WİGGERS", "Canlı Kalp Döngüsü (Wiggers Diyagramı)", "EKG · LV/Aort Basıncı · S1/S2 kapak sesleri",
        AtlasVisual::WiggersCycle, 1, MurmurType::Normal, 6,
        {
            "1. Atriyal Sistol (P dalgası): Ventrikül dolumunun son %20'sini ('atrial kick') tamamlar.",
            "2. İzovolümetrik Kasılma (QRS): LV basıncı LA'yı geçer -> Mitral kapanır = S1 ('LUB')!",
            "3. Ejeksiyon Fazı (ST): LV basıncı >80 mmHg -> Aort kapağı açılır, kan aortaya atılır (~120 mmHg).",
            "4. İzovolümetrik Gevşeme (T sonu): LV düşer -> Aort kapağı kapanır = S2 ('DUB') + Dikrotik Çentik!",
            "5. Hızlı & Yavaş Dolum (Diyastol): LV < LA olunca Mitral açılır; diyastol sistolden uzundur.",
            "S3 (hızlı dolumda volüm yükü/KKY); S4 (sert LV'ye atriyal kasılma/LVH — AF'de duyulmaz!)."
        }
    },
    {
        AtlasGroup::Anatomy, "SESLER", "Kalp Sesleri (S1-S4) & S2 Çiftleşmesi", "Fizyolojik · Geniş · Sabit (ASD) · Paradoksal",
        AtlasVisual::PhonoValve, 1, MurmurType::Normal, 6,
        {
            "S1 (Mitral + Triküspit kapanma): QRS ile başlar. Mitral darlıkta sert; MY ve 1° AV blokta yumuşar.",
            "S2 (Aort A2 + Pulmoner P2): T sonu. Fizyolojik çiftleşme: İnspiryumda venöz dönüş↑ -> P2 gecikir!",
            "Sabit S2 Çiftleşmesi (Solunumla değişmez): ASD! Geniş Çiftleşme: RBBB veya Pulmoner darlık.",
            "Paradoksal S2 Çiftleşmesi (Ekspiryumda açılır!): LBBB veya ağır Aort Darlığı (A2 gecikir!).",
            "S3 ('Ken-tuc-ky'): Erken diyastolde hızlı dolum -> Gençte normal; >40 yaşta HFrEF/volüm yükü!",
            "S4 ('Ten-nes-see'): Geç diyastol atriyal vuru -> Sert LV (HT, AD, HKMP); AF'de ASLA duyulmaz!"
        }
    },
    {
        AtlasGroup::Anatomy, "OSKÜLT.", "Oskültasyon Odakları & Dinamik Manevralar", "Carvallo · Valsalva · Çömelme · Handgrip kuralları",
        AtlasVisual::PhonoValve, 1, MurmurType::AorticStenosis, 6,
        {
            "4 Ana Odak: Aort (Sağ 2. İKA), Pulmoner (Sol 2. İKA), Triküspit (Sol 4-5), Mitral (Apeks 5. İKA) + Erb (Sol 3).",
            "Carvallo İşareti: İnspiryum sağ kalbe dönüşü artırır -> Sağ üfürümler (TY, PD) inspiryumda ARTAR!",
            "Önyükü AZALTANLAR (Valsalva / Ayağa Kalkma): Çoğu üfürüm azalır; YALNIZCA HKMP ve MVP ARTAR!",
            "Önyükü ARTIRANLAR (Çömelme / Bacak Kaldırma): AD, MY, AY artar; HKMP ve MVP AZALIR!",
            "Ardyükü ARTIRANLAR (El Sıkma / Handgrip): Sol kaçak üfürümleri (MY, AY, VSD) ARTAR; AD ve HKMP azalır.",
            "Levine Evrelemesi: 1-3/6 (tril yok), 4/6 (palpabl TRİL başlar!), 5-6/6 (stetoskop kenarıyla/temassız)."
        }
    },
    {
        AtlasGroup::Anatomy, "AD", "Aort Darlığı (Sistolik Elmas Üfürümü)", "Sağ 2. İKA -> Karotise yayılan kreşendo-dekreşendo",
        AtlasVisual::PhonoValve, 51, MurmurType::AorticStenosis, 5,
        {
            "Oskültasyon: Sağ 2. İKA'da sert kreşendo-dekreşendo (elmas) sistolik üfürüm -> Karotislere yayılır!",
            "Nabız & Bulgular: Pulsus parvus et tardus (zayıf ve geç yükselen nabız), S2 yumuşar/paradoksal çift.",
            "Klasik Triad (SAD): Angina, Senkop (eforla), Dispne (KKY — semptom çıkınca prognoz hızla kötüleşir!).",
            "EKG İpucu: LVH + V5-V6 strain paterni, bazen LBBB veya kalsifik AV blok.",
            "Tedavi / KVC: Vazodilatatörlerden kaçın! Semptomatik ağır AD (AVA <1 cm^2) -> AVR veya TAVI!"
        }
    },
    {
        AtlasGroup::Anatomy, "AY", "Aort Yetmezliği (Erken Diyastolik Üfürüm)", "Sol 3. İKA (Erb) · Geniş nabız basıncı · Sıçrayıcı nabız",
        AtlasVisual::PhonoValve, 51, MurmurType::AorticRegurg, 5,
        {
            "Oskültasyon: Sol 3. İKA'da (Erb) öne eğilip ekspiryumda duyulan yumuşak erken diyastolik dekreşendo!",
            "Nabız & Tansiyon: GENİŞ nabız basıncı (örn. 160/50 mmHg), sıçrayıcı nabız (Corrigan / Water-hammer).",
            "Austin-Flint Üfürümü: Aort jeti mitral kapağa çarpar -> fonksiyonel mitral darlık rulmanı!",
            "EKG İpucu: Sol ventrikül volüm yüküne bağlı yüksek voltaj LVH ve derin dar Q.",
            "Tedavi: Kronikte vazodilatatör; semptomatik veya EF <%55 / LVESD >50 mm ise Cerrahi AVR (Akut AY = Acil!)."
        }
    },
    {
        AtlasGroup::Anatomy, "MD", "Mitral Darlık (Açılma Sesi + Rulman)", "Apeks · Sert S1 · Opening Snap · Sol atriyal büyüme",
        AtlasVisual::PhonoValve, 68, MurmurType::MitralStenosis, 5,
        {
            "Oskültasyon: Apekste sol yan pozisyonda SERT S1 + Açılma Sesi (OS) + diyastolik düşük frekanslı rulman!",
            "Ağırlık İpucu: S2 ile OS arası mesafe ne kadar KISA ise sol atriyum basıncı o kadar yüksek (MD ağır!).",
            "Klinik: Efor dispnesi, ortopne, hemoptizi, ses kısıklığı (Ortner), AF ve sistemik emboli (inme!).",
            "EKG İpucu: Geniş çift tepeli P-Mitrale (LAE), Atriyal Fibrilasyon, ileri dönemde RVH + sağ aks.",
            "Tedavi: Hız kontrolü (Beta-bloker) + AF varsa KESİN VARFARİN (DOAC değil!) + Balon Valvüloplasti/MVR."
        }
    },
    {
        AtlasGroup::Anatomy, "MY", "Mitral Yetmezlik (Holosistolik Üfürüm)", "Apeks -> Sol koltukaltına yayılan pansistolik üfürüm",
        AtlasVisual::PhonoValve, 68, MurmurType::MitralRegurg, 5,
        {
            "Oskültasyon: Apekste S1'i örten, sol aksillaya yayılan yüksek frekanslı holosistolik (pansistolik) üfürüm.",
            "Dinamik: El sıkma (Handgrip) ve çömelme üfürümü ARTIRIR; yumuşak S1 ve S3 duyulabilir.",
            "Nedenler: MVP/dejeneratif, iskemik (papiller kas rüptürü -> Akut MY & şok!), dilate KMP, endokardit.",
            "EKG İpucu: LAE (P-Mitrale), AF ve sol ventrikül hipertrofisi.",
            "Tedavi: Kronikte cerrahi onarım/MVR (semptom veya EF <%60); Akut MY -> IV Nitrat/IABP + Acil Cerrahi!"
        }
    },
    {
        AtlasGroup::Anatomy, "TY", "Triküspit Yetmezliği (Carvallo Pozitif)", "Sol alt sternal · İnspiryumda artar · Dev v dalgası",
        AtlasVisual::PhonoValve, 69, MurmurType::TricuspidRegurg, 5,
        {
            "Oskültasyon: Sol 4-5. İKA'da holosistolik üfürüm; İNSPİRYUMDA belirgin artar (Carvallo işareti!).",
            "Fizik Muayene: Boyun veninde dev sistolik c-v dalgaları, pulsatil karaciğer, asit ve bacak ödemi.",
            "Nedenler: Çoğunlukla fonksiyonel (pulmoner HT, sağ kalp yetmezliği); IV ilaç kullananlarda endokardit!",
            "EKG İpucu: RAE (P-Pulmonale), sağ aks sapması, RVH veya atriyal fibrilasyon.",
            "Tedavi: Altta yatan pulmoner HT/sol kalp tedavisi, loop diüretikler, seçilmiş olguda kapak onarımı."
        }
    },
    {
        AtlasGroup::Anatomy, "HKMP", "HKMP Üfürümü (Valsalva ile Artar!)", "Dinamik çıkış yolu darlığı · Genç sporcu ani ölüm",
        AtlasVisual::PhonoValve, 75, MurmurType::HkmpMurmur, 5,
        {
            "Oskültasyon: Sol alt sternal kenarda sistolik kreşendo-dekreşendo üfürüm (karotise YAYILMAZ!).",
            "Altın Ayrım: Valsalva ve ayağa kalkma (önyük↓) üfürümü ARTIRIR; çömelme AZALTIR (AD'nin tam tersi!).",
            "EKG İpucu: Belirgin LVH + lateral/inferior derin dar hançer Q (<40 ms) + dev apikal T negatifliği!",
            "Risk: Genç sporcularda egzersize bağlı ani kardiyak ölümün (VF/VT) bir numaralı nedenidir!",
            "Tedavi: Beta-bloker / Verapamil (negatif inotrop). Digoksin, diüretik ve vazodilatatörden KAÇIN!"
        }
    },
    {
        AtlasGroup::Anatomy, "ANATOMİ", "Kalp Odacıkları, Kapaklar & Akış", "Dolaşım sırası ve duvar kalınlık farkı",
        AtlasVisual::WiggersCycle, 1, MurmurType::Normal, 5,
        {
            "Akış: VKS/VKİ -> Sağ Atriyum -> Triküspit -> Sağ Ventrikül -> Pulmoner Kapak -> Akciğer.",
            "Akciğer -> 4 Pulmoner Ven -> Sol Atriyum -> Mitral Kapak -> Sol Ventrikül -> Aort -> Sistemik.",
            "Sol ventrikül duvarı sağ ventrikülden ~3 kat kalındır (yüksek sistemik basınç: 120 vs 25 mmHg).",
            "Atriyal fibrozis veya dilatasyon pulmoner ven ostiyumlarını gererek AF'yi tetikler.",
            "Koroner sinüs miyokardın venöz kanını doğrudan Sağ Atriyuma döker."
        }
    },
    {
        AtlasGroup::Anatomy, "KORONER", "Koroner Arter Anatomisi & Dominans", "Miyokardın kanlanması ve diyastolik dolum",
        AtlasVisual::Ecg12Lead, 35, MurmurType::Normal, 5,
        {
            "Sol Ana Koroner (LMCA) -> LAD (Anterior + Septum + Apeks) ve LCx (Lateral + bazen Posteriyor).",
            "Sağ Koroner Arter (RCA) -> Sağ Ventrikül + İnferior duvar (%80 sağ dominant PDA dalı).",
            "İleti Sistemi Kanlanması: SA düğüm %60 RCA / %40 LCx; AV düğüm %90 RCA! (İnf MI'da AV blok sık!).",
            "Sol ventrikül koroner perfüzyonu başlıca DİYASTOLDE gerçekleşir (sistolde damarlar sıkışır).",
            "Taşikardi diyastolü kısalttığı için iskemik kalpte koroner perfüzyonu hızla bozar!"
        }
    },
    {
        AtlasGroup::Anatomy, "STARLİNG", "Frank-Starling, Önyük & Ardyük", "Atım hacmini (SV) belirleyen 3 temel mekanizma",
        AtlasVisual::BpWave, 1, MurmurType::Normal, 5,
        {
            "Önyük (Preload): Diyastol sonu duvar gerilimi (EDV). Venöz dönüş artarsa lifler uzar -> SV artar!",
            "Frank-Starling Yasası: Belirli bir sınıra kadar daha fazla dolum = daha güçlü kasılma (akciğer ödemi sınırı!).",
            "Ardyük (Afterload): LV'nin kanı atarken yendiği direnç (SVR / Aort basıncı). Ardyük artarsa SV düşer.",
            "Kontraktilite (İnotropi): Önyükten bağımsız kasılma gücü (Sempatik/Ca++ artırır; iskemi/asidoz azaltır).",
            "Laplace Yasası (Duvar Stresi = P×r / 2h): Kalp büyüdükçe (r↑) O2 ihtiyacı artar; LVH (h↑) telafi eder."
        }
    },
    {
        AtlasGroup::Anatomy, "DEBİ", "Kardiyak Debi (CO), EF & Nabız Basıncı", "Temel hemodinamik denklemler",
        AtlasVisual::BpWave, 1, MurmurType::Normal, 5,
        {
            "Kardiyak Debi: CO = HR × SV (Normal: 72 × 70 mL ~ 5.0 L/dk). Kardiyak İndeks = CO / BSA (2.5-4.0).",
            "Atım Hacmi: SV = EDV (~120 mL) - ESV (~50 mL) = ~70 mL.",
            "Ejeksiyon Fraksiyonu: EF = (SV / EDV) × 100 (Normal ≥%55; HFrEF ≤%40).",
            "Nabız Basıncı: PP = SBP - DBP (Normal 30-50 mmHg). Geniş PP = Aort Yetmezliği, sert damar, tirotoksikoz.",
            "Dar PP (<25 mmHg): Hipovolemi, tamponad, ağır aort darlığı veya kardiyojenik şok işaretidir!"
        }
    },
    {
        AtlasGroup::Anatomy, "PERİKARD", "Perikard, Duvar Katmanları & Tamponad", "Endokard · Miyokard · Epikard · Beck Triadı",
        AtlasVisual::EcgSingle, 72, MurmurType::Normal, 5,
        {
            "İçten dışa: Endokard (subendokard iskemiye en duyarlı!) -> Miyokard -> Epikard -> Perikard.",
            "Subendokardiyal bölge en yüksek duvar basıncına maruz kaldığı için iskemiden ilk etkilenir.",
            "Perikard esnek değildir: Hızlı biriken 150-200 mL sıvı bile kalbin dolumunu bozar -> Tamponad!",
            "Beck Triadı (Tamponad): Hipotansiyon + Boyun ven dolgunluğu (JVD) + Derinden gelen kalp sesleri.",
            "Pulsus Paradoksus: İnspiryumda SBP'nin >10 mmHg düşmesi (Tamponad, ağır astım, konstriktif perikardit)."
        }
    },

    // ==================== C. DOLAŞIM, TANSİYON, EFOR & ACLS (12 Modül) ====================
    {
        AtlasGroup::Circulation, "BP=CO×SVR", "Kan Basıncı Fizyolojisi & Poiseuille", "Tansiyonu ve akımı yöneten fizik yasaları",
        AtlasVisual::BpWave, 1, MurmurType::Normal, 5,
        {
            "Temel Denklem: MAP = (CO × SVR) + CVP. Organ perfüzyonu için hedef MAP ≥65 mmHg!",
            "Ortalama Arter Basıncı: MAP ~ DBP + 1/3 (SBP - DBP). (120/80 -> MAP ~ 93 mmHg).",
            "Poiseuille Yasası: Damar direnci R ~ (8 × viskozite × L) / (pi × r^4) -> Yarıçapın 4. kuvveti!",
            "Arteriyol yarıçapı %50 daralırsa direnç 16 KAT artar! SVR'nin ana kontrol noktası arteriyollerdir.",
            "Büyük arterler (Aort) elastik 'Windkessel' etkisiyle diyastolde de kesintisiz kan akımı sağlar."
        }
    },
    {
        AtlasGroup::Circulation, "NÖRAL", "Hızlı Düzenleme: Baroreseptör & Otonom", "Saniyeler içinde tansiyonu dengeleyen refleksler",
        AtlasVisual::BpWave, 1, MurmurType::Normal, 5,
        {
            "Baroreseptörler (Karotis sinüsü CN IX, Aort arkı CN X): Gerilime duyarlıdır; beyin sapı NTS'ye gider.",
            "Tansiyon düşerse: Baroreseptör ateşi azalır -> Sempatik↑ (HR↑, inotropi↑, SVR↑) + Vagal↓.",
            "Tansiyon çıkarsa: Baroreseptör ateşi artar -> Vagal↑ (HR↓) + Sempatik↓ (vazodilatasyon).",
            "Periferik Kemoreseptörler: PaO2 <60 mmHg, pH↓, PaCO2↑ durumlarında solunum ve sempatiği uyarır.",
            "Cushing Refleksi (KİBAS): Hipertansiyon + Bradikardi + Düzensiz solunum (beyin herniasyon alarmı!)."
        }
    },
    {
        AtlasGroup::Circulation, "HORMON", "Hormonal & Lokal Düzenleme (RAAS / NO)", "Saatler-günler süren volüm ve damar tonusu kontrolü",
        AtlasVisual::BpWave, 1, MurmurType::Normal, 6,
        {
            "RAAS: Böbrek perfüzyonu düşerse Renin -> Ang-I -> (ACE) -> Ang-II (güçlü vazokonstriksiyon!).",
            "Ang-II -> Adrenal korteksten Aldosteron -> Toplayıcı kanalda Na+/su tutulumu, K+/H+ atılımı.",
            "ADH (Vazopresin): Yüksek ozmolalite veya ağır hipovolemide V2 (su tutulumu) + V1 (vazokonstriksiyon).",
            "ANP / BNP: Atriyum/ventrikül gerilince salınır -> Natriürez, vazodilatasyon, RAAS inhibisyonu!",
            "Endotel Dengesi: Nitrik Oksit (NO) & Prostasiklin (vazodilatasyon) vs Endotelin-1 (vazokonstriksiyon).",
            "Lokal Otoregülasyon: Beyin/kalp/böbrek metabolitleri (adenozin, CO2, H+, K+) damarları lokal genişletir."
        }
    },
    {
        AtlasGroup::Circulation, "MİKRO", "Starling Kapiller Kuvvetleri & Ödem", "Damar içi ve interstisyel sıvı dengesi",
        AtlasVisual::BpWave, 1, MurmurType::Normal, 5,
        {
            "Filtrasyon (Dışa iten): Kapiller hidrostatik basınç (Pc) + İnterstisyel onkotik basınç (pi-i).",
            "Reabsorpsiyon (İçe çeken): Plazma onkotik basıncı (pi-c, başlıca Albümin) + İnterstisyel Pc.",
            "Fazla süzülen sıvıyı lenfatik sistem dolaşıma geri döndürür.",
            "Ödem Nedenleri: 1) Pc↑ (KKY, venöz tıkanıklık), 2) Albümin↓ (nefrotik, siroz), 3) Geçirgenlik↑ (sepsis).",
            "Sol KKY -> Pulmoner kapiller basınç (PCWP) >18-25 mmHg -> Akut Akciğer Ödemi!"
        }
    },
    {
        AtlasGroup::Circulation, "TANSİYON", "Hipertansiyon Evreleri & HT Acilleri", "Sınıflandırma, hedef organ ve acil yönetim",
        AtlasVisual::BpWave, 1, MurmurType::Normal, 6,
        {
            "Normal <120/80 · Yüksek 120-129/<80 · Evre 1: 130-139/80-89 · Evre 2: ≥140/90 mmHg.",
            "Hipertansif Acil (Emergency): ≥180/120 + Akut Hedef Organ Hasarı (İnme, ACS, Akciğer ödemi, Diseksiyon).",
            "Hipertansif İvedi (Urgency): ≥180/120 ama organ hasarı YOK -> Oral tedaviyle 24-48 saatte yavaş düşür.",
            "Acilde Hedef: İlk 1 saatte MAP'i en fazla %20-25 düşür (ani düşüş beyin/böbrek iskemisi yapar!).",
            "İstisna — Aort Diseksiyonu: İlk 20 dk'da HR <60 ve SBP <120 mmHg hedefle (Önce IV Beta-Bloker!).",
            "İlk Basamak Kronik HT: ACEi/ARB, KKB (Amlodipin), Tiyazid diüretik (ek hastalığa göre seç)."
        }
    },
    {
        AtlasGroup::Circulation, "4 ŞOK", "4 Şok Tipi Hemodinamik Karşılaştırma", "CO · SVR · Önyük (CVP/PCWP) ile anında ayrım",
        AtlasVisual::BpWave, 3, MurmurType::Normal, 5,
        {
            "1. Hipovolemik Şok (Kanama/dehidratasyon): Önyük↓↓ · CO↓↓ · SVR↑↑ (Soğuk-soluk ekstremite). Tedavi: Sıvı/Kan.",
            "2. Kardiyojenik Şok (Geniş MI/kapak): Önyük↑↑ (Akciğer ödemi!) · CO↓↓ · SVR↑↑. Tedavi: Dobutamin + PKG.",
            "3. Distribütif Şok (Sepsis/Anafilaksi/Nörojenik): Önyük↓ · CO↑ (erken) · SVR↓↓ (Sıcak!). Tedavi: Sıvı + Noradrenalin.",
            "4. Obstrüktif Şok (Tamponad/Masif PE/Tansiyon Pnömotoraks): Önyük(CVP)↑↑ · CO↓↓ · SVR↑↑. Tedavi: Mekanik çözüm!",
            "Altın Kural: Şok = Doku hipoperfüzyonu (Laktat↑, idrar <0.5 mL/kg/sa, bilinç bulanıklığı)!"
        }
    },
    {
        AtlasGroup::Circulation, "EFOR/SENK", "Efor Testi, Holter & Senkopta EKG", "Pozitiflik, kesin sonlandırma ve senkop taraması",
        AtlasVisual::EcgSingle, 38, MurmurType::Normal, 6,
        {
            "Efor Pozitifliği: J+80 ms'de ≥1 mm horizontal/downsloping ST↓ (up-sloping ≥1.5-2 mm).",
            "Efor Yorumlanamaz (Görüntüleme Stresi Seç!): LBBB, WPW, Pacemaker ritmi ve bazal ≥1 mm ST↓!",
            "Efor Kesin Sonlandırma: SBP'de >10 mmHg düşüş + iskemi, ST↑ >1 mm (Q'suz), sürekli VT, orta-ağır angina!",
            "Holter (24-72 sa): İstirahatte yakalanmayan paroksismal AF, >3 sn duraklama veya NSVT araştırır.",
            "Senkopta 6 Kırmızı Bayrak (EKG): Brugada, Uzun/Kısa QT, WPW, HKMP, ARVC (Epsilon), Bifasiküler/AV blok!",
            "Kural: Wellens sendromlu hastaya KESİNLİKLE efor testi yapılmaz -> doğrudan anjiyografi!"
        }
    },
    {
        AtlasGroup::Circulation, "ACLS-1", "ACLS: Kardiyak Arrest Akışı", "Şoklanabilir (VF/pVT) vs. Şoklanamaz (Asistoli/PEA)",
        AtlasVisual::EcgSingle, 20, MurmurType::Normal, 6,
        {
            "1. Nabızsız Hasta -> Derhal Yüksek Kalite KPR (100-120/dk, 5-6 cm, tam göğüs gevşemesi) + O2 + Monitör!",
            "2. ŞOKLANABİLİR (VF / Nabızsız VT): Derhal Şok (Bifazik 200 J) -> 2 dk KPR -> Ritim Kontrolü!",
            "   2. şok sonrası IV Adrenalin 1 mg (her 3-5 dk); 3. şok sonrası IV Amiodaron 300 mg (veya Lidokain)!",
            "3. ŞOKLANAMAZ (Asistoli / PEA): ŞOKLAMA! Hemen IV Adrenalin 1 mg + kesintisiz 2 dk KPR döngüsü.",
            "4. Geri Döndürülebilir 5H: Hipovolemi, Hipoksi, H+ (Asidoz), Hipo/Hiperkalemi, Hipotermi.",
            "5. Geri Döndürülebilir 5T: Tansiyon Pnömotoraks, Tamponad, Toksinler, Tromboz (Pulmoner & Koroner)."
        }
    },
    {
        AtlasGroup::Circulation, "ACLS-2", "ACLS: Bradikardi & Taşikardi Yönetimi", "Anstabil kriterleri · Atropin/Pacing · Kardiyoversiyon",
        AtlasVisual::EcgSingle, 13, MurmurType::Normal, 6,
        {
            "5 Anstabil Kriteri: Hipotansiyon, Bilinç Değişikliği, Şok Bulgusu, İskemik Göğüs Ağrısı, Akut KKY!",
            "Semptomatik Bradikardi: IV Atropin 1 mg (maks 3 mg). Yanıtsızsa -> Transkutanöz Pacing veya Dopamin/Adrenalin!",
            "Anstabil Taşikardi (Nabızlı!): Derhal SENKRONİZE KARDİYOVERSİYON (SYNC düğmesini mutlaka aç!).",
            "Stabil Dar Düzenli (SVT): Modifiye Valsalva -> IV Adenozin 6 mg hızlı puşe -> 12 mg.",
            "Stabil Geniş Düzenli (VT): IV Amiodaron 150 mg (10 dk'da) veya Prokainamid; şüphede VT kabul et!",
            "Düzensiz Geniş (AF+WPW): AV bloker YASAK -> Senkronize kardiyoversiyon veya IV Prokainamid!"
        }
    },
    {
        AtlasGroup::Circulation, "ACLS-3", "ACLS: Akut Koroner Sendrom (İlk 10 Dk)", "STEMI / NSTEMI acil kapı-balon akışı",
        AtlasVisual::Ecg12Lead, 34, MurmurType::Normal, 5,
        {
            "İlk 10 dk'da 12-Derivasyon EKG çek (İnferior STEMI ise V4R; V1-V3 ST↓ ise V7-V9 ekle!).",
            "MONA (Akılcı): Aspirin 300 mg çiğne; SpO2 <%90 ise O2; Ağrı için Nitrat (RV MI/hipotansiyon yoksa!).",
            "STEMI Hedefi: Kapı-Balon <90 dk (Primer PKG)! 120 dk içinde PKG yoksa 30 dk içinde Fibrinolitik.",
            "Antikoagülan + 2. Antiagregan: IV Heparin/Enoksaparin + P2Y12 (Tikagrelor/Prasugrel/Klopidogrel).",
            "İlk EKG normal ama ağrı sürüyorsa 15-30 dk'da bir SERİ EKG çek ve yüksek duyarlıklı Troponin izle!"
        }
    },
    {
        AtlasGroup::Circulation, "ACLS-4", "ACLS: Akut Akciğer Ödemi & HT Acil", "Önyük/Ardyük düşürme ve non-invaziv solunum",
        AtlasVisual::BpWave, 3, MurmurType::Normal, 5,
        {
            "1. Hastayı dik oturt + SpO2 <%90 ise O2 + solunum sıkıntısında erken CPAP / BiPAP (önyük↓, oksijenasyon↑)!",
            "2. SBP ≥100 mmHg ise IV/Dilaltı Nitrogliserin (venodilatasyonla akciğer basıncını dakikalar içinde düşürür).",
            "3. Volüm fazlalığında IV Furosemid (40-80 mg) -> venodilatasyon + diürez.",
            "4. Aort Diseksiyonu Acili: ÖNCE IV Beta-Bloker (Esmolol/Labetalol, HR <60) SONRA Nikardipin (SBP <120)!",
            "5. Hipertansif Ensefalopati / İnme: IV Labetalol veya Nikardipin ile ilk saatte MAP'i maks %20-25 düşür."
        }
    },
    {
        AtlasGroup::Circulation, "ACLS-5", "ACLS: Hiperkalemi Acil 3 Adım", "Membran Koru -> Hücreye Sok -> Vücuttan At",
        AtlasVisual::EcgSingle, 43, MurmurType::Normal, 5,
        {
            "ADIM 1 (Membran Koru — 1-3 dk!): EKG değişikliği varsa derhal %10 IV Kalsiyum Glukonat 10 mL (K+'yı düşürmez!).",
            "ADIM 2 (Hücreye Sok — 15-30 dk!): 10 Ünite Regüler İnsülin + %20/%50 Dekstroz IV (hipoglisemiyi izle!).",
            "   Ek destek: Nebülize Salbutamol (10-20 mg) ve metabolik asidoz varsa IV Sodyum Bikarbonat.",
            "ADIM 3 (Vücuttan At): İdrar çıkışı varsa IV Furosemid + izotonik; oral K+ bağlayıcılar (SZC/Patiromer).",
            "Dirençli hiperkalemi veya anürik böbrek yetmezliğinde KESİN çözüm: Acil Hemodiyaliz!"
        }
    }
}};

// 22 Essential Cardiac, Hemodynamic & Emergency Drugs (Atlas -> İlaçlar)
struct DrugCard {
    const char* name;
    const char* cls;
    const char* target;
    const char* ecg_effect;
    const char* hemo_effect;
    const char* warning;
    LabDrug     lab_link;
};

inline constexpr size_t kDrugCount = 22;

inline constexpr std::array<DrugCard, kDrugCount> kDrugCards = {{
    {
        "Beta-Bloker (Metoprolol / Esmolol)", "Sınıf II · Beta-1 Blokeri",
        "SA & AV düğümde Beta-1 reseptör blokajı -> cAMP ve Ca++ girişi azalır.",
        "Hız↓, PR uzar; SVT/AF'de ventrikül hızını kontrol eder.",
        "Kontraktilite↓, CO↓, Renin↓ -> Kan basıncı ve miyokard O2 tüketimi düşer.",
        "Dekompanse KKY, kardiyojenik şok, 2./3. derece AV blok ve ağır astımda kaçın!",
        LabDrug::BetaBlocker
    },
    {
        "Verapamil / Diltiazem", "Sınıf IV · Non-DHP KKB",
        "AV/SA düğümde L-tipi Ca++ kanallarını bloke eder.",
        "PR belirgin uzar, AV iletim yavaşlar; AF/Flatter hız kontrolü ve SVT.",
        "Hafif arteriyoler vazodilatasyon (SVR↓) + negatif inotropi (BP düşer).",
        "HFrEF (düşük EF), AV blok ve AF+WPW'de KONTRENDİKE (VF tetikler)!",
        LabDrug::Verapamil
    },
    {
        "Adenozin (IV Hızlı Bolus)", "Endojen Pürin Nükleozid",
        "A1 reseptörü -> IK-ACh (K+ çıkışı) açılır + cAMP↓ -> AV düğüm hiperpolarize.",
        "6-10 sn geçici tam AV blok -> AVNRT/AVRT'yi kırar, Flatterde F dalgasını açar.",
        "Kısa süreli vazodilatasyon, kızarma, göğüs sıkışması (yarı ömür <10 sn).",
        "Ağır astım/bronkospazm ve düzensiz geniş QRS'te (AF+WPW) VERME!",
        LabDrug::Adenosine
    },
    {
        "Amiodaron", "Sınıf III (Çok Kanallı)",
        "Başlıca IKr K+ kanal blokajı (+ hafif Na+, Beta ve Ca++ blokajı).",
        "Faz 3 uzar -> QTc belirgin uzar, hız↓, PR↑ (düşük TdP oranı ama takip et!).",
        "IV yüklemede vazodilatasyon/hipotansiyon yapabilir; EF'si düşük hastada güvenlidir.",
        "Uzun vadede tiroid, akciğer fibrozisi, KCFT ve kornea toksisitesi izle.",
        LabDrug::Amiodarone
    },
    {
        "Lidokain", "Sınıf Ib · Na+ Kanal Blokeri",
        "İskemik/depolarize ventrikül miyositinde hızlı Na+ kanallarını bloke eder.",
        "QRS'i neredeyse değiştirmez, AP süresini (QT) hafif kısaltır; VT/VF'de 2. seçenek.",
        "Minimal hemodinamik etki (kan basıncını ve kontraktiliteyi belirgin düşürmez).",
        "Yüksek dozda SSS toksisitesi (ağız çevresi uyuşma, kulak çınlaması, nöbet).",
        LabDrug::None
    },
    {
        "Flekainid / Propafenon", "Sınıf Ic · Güçlü Na+ Blokeri",
        "Açık hızlı Na+ kanallarına güçlü bağlanır -> Faz 0 hızı belirgin düşer.",
        "QRS belirgin genişler! Yapısal normal kalpte paroksismal AF ('pill-in-the-pocket').",
        "Hafif negatif inotropi.",
        "KAH / geçirilmiş MI / yapısal kalp hastalığında KONTRENDİKE (CAST mortalitesi)!",
        LabDrug::Flecainide
    },
    {
        "Digoksin", "Kardiyak Glikozid",
        "Na+/K+-ATPaz inhibisyonu (inotrofik) + santral vagal tonus artışı.",
        "Hız↓, PR↑, kepçe (Dali) ST çökmesi, kısa QT. Toksisitede: VES/Bigemine/Bloklu AT.",
        "Hafif pozitif inotropi (SV↑); tansiyonu düşürmeden AF hızını kontrol eder.",
        "Hipokalemi, hipomagnezemi ve böbrek yetmezliğinde hızla toksik olur! WPW'de YASAK.",
        LabDrug::Digoxin
    },
    {
        "Atropin", "Antimuskarinik (M2 Blokeri)",
        "SA ve AV düğüm üzerindeki parasempatik (vagal) freni kaldırır.",
        "Sinüs hızı artar, PR kısalır; semptomatik sinüs bradikardisi ve Mobitz I'de ilk ilaç.",
        "Kalp hızı artışı üzerinden CO ve kan basıncını yükseltir.",
        "İnfranodal blokta (Mobitz II / geniş QRS Tam Blok) ETKİSİZDİR -> Pacing geciktirme!",
        LabDrug::Atropine
    },
    {
        "Adrenalin (Epinefrin)", "Alfa + Beta-1/2 Agonist",
        "Düşük dozda Beta-1/2 (hız/inotropi); yüksek dozda Alfa-1 (vazokonstriksiyon).",
        "Sinüs hızı↑, ektopi/VES ve miyokard O2 tüketimi artar; kardiyak arrest temel ilacı.",
        "CO↑, SVR↑ -> Anafilaksi ve kardiyak arrestte yaşam kurtarıcı MAP artışı.",
        "Taşiaritmi, miyokard iskemisi ve ağır hipertansiyon riski.",
        LabDrug::Epinephrine
    },
    {
        "Noradrenalin (Norepinefrin)", "Güçlü Alfa-1 > Beta-1",
        "Periferik arteriyollerde güçlü Alfa-1 vazokonstriksiyon + hafif Beta-1 destek.",
        "Refleks baroreseptör nedeniyle kalp hızını fazla artırmaz (adrenalinden az aritmojenik).",
        "SVR↑↑ ve MAP↑↑ — Septik ve vazoplejik şokta İLK SEÇENEK vazopressör!",
        "Önce hipovolemiyi sıvıyla düzelt; ekstravazasyonda doku nekrozu riski (santral yol).",
        LabDrug::None
    },
    {
        "Dobutamin", "Beta-1 İnotrop (Hafif Beta-2)",
        "Miyokard Beta-1 reseptörlerini uyarır (cAMP↑ -> kontraktilite↑), hafif Beta-2 dilatasyon.",
        "Sinüs hızı ve atriyal/ventriküler ektopi artabilir; iskemi takibi gerekir.",
        "Kontraktilite↑↑ ve CO↑↑, SVR hafif↓ -> Kardiyojenik şok ve düşük debili KKY desteği!",
        "SVR'yi düşürebildiği için ağır hipotansiyonda Noradrenalin ile kombine edilir!",
        LabDrug::None
    },
    {
        "Dopamin", "Doza Bağımlı Katekolamin",
        "Düşük (1-3): D1; Orta (3-10): Beta-1 inotrop/kronotrop; Yüksek (>10): Alfa-1 vazopressör.",
        "Taşikardi ve aritmi (AF/VT) riski Noradrenalinden belirgin yüksektir!",
        "Semptomatik bradikardide pacing öncesi 2. seçenek infüzyon olarak kullanılır.",
        "Septik şokta Noradrenalin yerine önerilmez (daha fazla aritmi ve mortalite!).",
        LabDrug::None
    },
    {
        "Nitrogliserin (Nitrat)", "Nitrik Oksit (NO) Donörü",
        "Damar düz kasında cGMP artışı -> Başlıca venodilatasyon + koroner dilatasyon.",
        "İskemik ST değişikliklerini geriletebilir; refleks sinüs taşikardisi yapabilir.",
        "Önyük (Preload)↓↓ -> LV duvar gerilimi, O2 ihtiyacı ve akciğer ödemi hızla azalır.",
        "Sağ Ventrikül MI, hipotansiyon (<90) ve son 24-48 saatte PDE-5 (sildenafil) alımında YASAK!",
        LabDrug::None
    },
    {
        "Labetalol / Nikardipin (IV)", "HT Acil & Diseksiyon İlaçları",
        "Labetalol: Alfa-1 + Beta bloker; Nikardipin: Vasküler selektif DHP Ca++ kanal blokeri.",
        "Labetalol kalp hızını ve duvar stresini düşürür (Aort Diseksiyonunda ilk basamak!).",
        "Kontrollü, titre edilebilir SVR ve kan basıncı düşüşü (inme, preeklampsi, HT acil).",
        "Labetalol: Astım/AV blok/KKY'de kaçın; ilk saatte MAP'i %25'ten fazla düşürme!",
        LabDrug::None
    },
    {
        "Sodyum Nitroprussid", "Arteriyel + Venöz NO Donörü",
        "Hem arteriyol hem venülleri saniyeler içinde güçlü gevşetir.",
        "Refleks taşikardi yapabilir; koroner çalma (steal) riski nedeniyle ACS'de tercih edilmez.",
        "Ardyük (SVR) ve Önyük hızla düşer — dirençli hipertansif aciller ve akut MY/AY.",
        "Uzun/yüksek doz infüzyonda SİYANÜR/TİYOSİYANAT toksisitesi (laktik asidoz) riski!",
        LabDrug::None
    },
    {
        "ACEi / ARB (Ramipril / Valsartan)", "RAAS İnhibitörü",
        "Ang-II oluşumunu (ACEi) veya AT1 reseptörünü (ARB) bloke eder.",
        "Doğrudan EKG dalgasını değiştirmez; ancak K+ yükseltebilir (hiperkalemiye dikkat!).",
        "Ardyük (SVR)↓ + Aldosteron↓ -> Tansiyon düşer, KKY ve post-MI remodeling'i önler.",
        "Gebelik, bilateral renal arter stenozu, anjiyoödem (ACEi) ve K+ >5.5'te KONTRENDİKE!",
        LabDrug::None
    },
    {
        "Furosemid / Tiyazid Diüretik", "Loop / Distal Tübül",
        "Na-K-2Cl (Loop) veya Na-Cl (Tiyazid) kotransporter blokajı -> Natriürez.",
        "K+ ve Mg++ kaybına yol açar -> Hipokalemi (düz T + U dalgası) ve QT uzaması!",
        "Plazma hacmi ve önyük (Preload)↓ -> Akut akciğer ödemi ve HT tedavisi.",
        "Elektrolitleri (K+/Mg++) sık kontrol et; hipovolemi ve böbrek fonksiyonunu izle.",
        LabDrug::None
    },
    {
        "Aspirin + P2Y12 (Tikagrelor / Klop.)", "Çift Antiagregan (DAPT)",
        "Aspirin COX-1 (TXA2↓); Klopidogrel/Tikagrelor/Prasugrel trombosit ADP P2Y12 bloku.",
        "Koroner trombüs büyümesini durdurur -> STEMI/NSTEMI'de mortaliteyi doğrudan azaltır!",
        "Doğrudan hemodinamik etkisi yoktur.",
        "Aktif kanama ve aort diseksiyonunu dışla; LMCA/KABG adayında P2Y12 zamanlamasını danış!",
        LabDrug::None
    },
    {
        "Heparin (UFH) / Enoksaparin", "Parenteral Antikoagülan",
        "Antitrombin-III'ü aktive ederek Faktör Xa (ve UFH'de Trombin IIa) inhibisyonu.",
        "ACS, Masif PE ve akut AF kardiyoversiyonunda pıhtı yayılımını önler.",
        "Doğrudan hemodinamik etkisi yoktur; UFH böbrek yetmezliğinde güvenlidir (aPTT ile izle).",
        "Kanama ve HIT (Heparine Bağlı Trombositopeni — trombosit >%50 düşüş!) açısından izle.",
        LabDrug::None
    },
    {
        "IV Magnezyum Sülfat", "Membran Stabilizatörü",
        "L-tipi Ca++ kanallarını ve Faz 2-3 erken ard-depolarizasyonları (EAD) baskılar.",
        "QT süresini kısaltmasa bile Torsades de Pointes'i durduran BİRİNCİL ilaçtır (2g IV)!",
        "Yüksek dozda hafif vazodilatasyon ve derin tendon refleks kaybı.",
        "Ağır böbrek yetmezliğinde birikebilir; DTR ve solunum depresyonunu izle.",
        LabDrug::MgSO4
    },
    {
        "IV Kalsiyum Glukonat %10", "Kardiyak Membran Koruyucu",
        "Miyosit eşik potansiyelini yukarı çekerek hiperkalemide uyarılabilirliği normalleştirir.",
        "Hiperkalemide geniş QRS ve Sine-Wave'i 1-3 dakikada daraltır (K+ düzeyini DÜŞÜRMEZ!).",
        "Hafif pozitif inotropi; hipokalsemik hipotansiyonda basınç toparlar.",
        "Etki süresi 30-60 dk'dır — mutlaka insülin+dekstroz / diyaliz ile K+'yı düşür!",
        LabDrug::CaGluconate
    },
    {
        "TCA Dozaşımı -> IV NaHCO3", "Toksikoloji · Na+ Blokeri",
        "TCA hızlı Na+ kanallarını bloke eder; IV NaHCO3 pH'ı artırıp Na+ yükleyerek bunu çözer.",
        "Sinüs taş. + QRS >100 ms + aVR R >3 mm -> NaHCO3 ile QRS hızla daralır!",
        "Alfa-1 blokajı nedeniyle ağır vazodilatasyon ve dirençli hipotansiyon gelişir.",
        "Sınıf Ia/Ic antiaritmikler (prokainamid vb.) KESİNLİKLE VERİLMEZ!",
        LabDrug::TcaTox
    }
}};

struct LeadWallInfo {
    LeadId      lead;
    const char* wall_tr;
    const char* artery_tr;
    const char* reciprocal_tr;
    uint16_t    sample_mi_id;
};

inline constexpr std::array<LeadWallInfo, 12> kLeadWallMap = {{
    { LeadId::I,   "Yüksek Lateral",     "LCx / LAD Diagonal",  "DIII, aVF",       60 },
    { LeadId::II,  "İnferior Duvar",     "RCA (%80) / LCx",     "DI, aVL",         35 },
    { LeadId::III, "İnferior (Sağ)",     "RCA (DIII > DII!)",   "DI, aVL",         35 },
    { LeadId::aVR, "Bazal Septum / LMCA","Sol Ana (LMCA)",      "Yaygın ST↓",      80 },
    { LeadId::aVL, "Yüksek Lateral",     "LAD D1 / LCx OM1",    "DIII, aVF",       60 },
    { LeadId::aVF, "İnferior Duvar",     "RCA (%80) / LCx",     "DI, aVL",         35 },
    { LeadId::V1,  "Septal / Sağ Vent.", "LAD Septal / RCA",    "Posteriyor ST↓",  61 },
    { LeadId::V2,  "Anteroseptal",       "Proksimal LAD",       "Posteriyor (V7-9)",34 },
    { LeadId::V3,  "Anterior Duvar",     "LAD",                 "DII, DIII, aVF",  34 },
    { LeadId::V4,  "Anterior / Apeks",   "LAD",                 "DII, DIII, aVF",  34 },
    { LeadId::V5,  "Apikolateral",       "LCx / Distal LAD",    "DIII, aVF",       36 },
    { LeadId::V6,  "Lateral Duvar",      "LCx",                 "DIII, aVF",       36 }
}};

struct DecisionNode {
    const char* question;
    int         yes_next;
    int         no_next;
};

struct DecisionResult {
    const char* title;
    const char* summary;
    uint16_t    pattern_id;
};

struct DecisionTree {
    const char*    name;
    int            node_count;
    DecisionNode   nodes[4];
    DecisionResult results[5];
};

inline constexpr size_t kDecisionTreeCount = 4;

inline constexpr std::array<DecisionTree, kDecisionTreeCount> kDecisionTrees = {{
    {
        "Taşikardi (>100/dk)", 4,
        {
            {"QRS Geniş mi (≥120 ms / ≥3 küçük kare)?", 1, 2},
            {"Ritim düzenli mi?", -1, -2},
            {"Ritim düzenli mi?", 3, -3},
            {"Her QRS öncesi net sinüs P var mı?", -4, -5}
        },
        {
            {"Monomorfik VT (Aksi kanıtlanana kadar!)", "Anstabil -> Şok; Stabil -> Amiodaron/Kardiyoversiyon.", 18},
            {"AF + WPW veya Polimorfik VT / Torsades!", "Düzensiz geniş QRS: AV bloker YASAK! MgSO4 / Şok.", 56},
            {"Atriyal Fibrilasyon (RVR) veya MAT", "P yok -> AF; ≥3 farklı P -> MAT (KOAH!).", 7},
            {"Sinüs Taşikardisi (Altta yatan neden ara)", "Ateş, hipovolemi, ağrı, anemi, PE veya sepsis araştır.", 3},
            {"AVNRT / SVT veya 2:1 Atriyal Flatter (~150)", "Valsalva -> IV Adenozin 6 mg (F dalgasını açar!).", 13}
        }
    },
    {
        "Bradikardi (<60/dk)", 4,
        {
            {"Her P dalgası QRS'e iletiliyor mu (1:1)?", 1, 2},
            {"Sinüs P dalgası (DII pozitif) var mı?", -1, -2},
            {"P ve QRS tamamen bağımsız (disosiye) mi?", -3, 3},
            {"İletilen vurularda PR aralığı giderek uzuyor mu?", -4, -5}
        },
        {
            {"Sinüs Bradikardisi", "Sporcuda normal; semptomatikse Atropin / ilaç kes.", 2},
            {"Kavşak Kaçış Ritmi (40-60/dk)", "SA düğüm baskılanmış -> ilaç, hiperkalemi, iskemi ara.", 11},
            {"3. Derece (Tam) AV Blok — ACİL!", "Transkutanöz pacing -> Kalıcı pacemaker hazırlığı!", 28},
            {"2. Derece Mobitz I (Wenckebach)", "AV düğüm bloğu; genelde benign/geçici, semptomatikte Atropin.", 25},
            {"2. Derece Mobitz II veya 2:1 Blok — ACİL!", "İnfranodal blok -> Atropin etkisiz, pacemaker hazırla!", 26}
        }
    },
    {
        "ST Elevasyonu", 4,
        {
            {"ST↑ belirli bir koroner bölgeye mi uyuyor?", 1, 2},
            {"Resiprokal ST↓ veya konveks şekil var mı?", -1, -2},
            {"Yaygın konkav ST↑ + PR depresyonu var mı?", -3, 3},
            {"V1-V2'de kubbeli ST↑ + negatif T var mı?", -4, -5}
        },
        {
            {"Akut STEMI (Ant / İnf / Lat) — ACİL!", "Derhal Primer PKG aktivasyonu! İnf'de V4R kontrol et.", 34},
            {"LBBB/LVH veya Anevrizma (Sgarbossa bak!)", "Eski EKG ile kıyasla; konkordan ST↑ = Sgarbossa MI!", 62},
            {"Akut Perikardit", "aVR'de PR↑ ve ST↓ tipik; NSAİİ + Kolşisin (antikoagülan yok).", 41},
            {"Brugada Sendromu Tip 1 — KRİTİK!", "Ani ölüm (VF) riski -> Ateşi düşür, kardiyoloji/ICD.", 46},
            {"Benign Erken Repolarizasyon", "J noktası çentikli, PR↓ yok, seri EKG'de stabil.", 64}
        }
    },
    {
        "Geniş QRS (≥120 ms)", 4,
        {
            {"Kalp hızı >100/dk (Taşikardi) mi?", -1, 1},
            {"QRS önünde dikey pacemaker spike var mı?", -2, 2},
            {"Kısa PR (<120 ms) + Delta dalgası var mı?", -3, 3},
            {"V1'de rSR' (M şekli / tavşan kulağı) var mı?", -4, -5}
        },
        {
            {"VT (veya TCA / Hiperkalemi / AF+WPW)", "Sivri T -> Ca Glukonat; aVR R>3mm -> NaHCO3; Nabızsız -> Şok!", 18},
            {"Ventriküler / Çift Odacıklı Pacemaker", "Her spike sonrası QRS (Capture) ve Sensing kontrol et.", 47},
            {"WPW Sendromu (Pre-eksitasyon)", "Kent aksesuar yolu; AF gelişirse AV bloker KONTRENDİKE!", 33},
            {"Sağ Dal Bloğu (RBBB)", "DI ve V5-V6'da geniş S; sol aks ekliyse Bifasiküler Blok.", 29},
            {"Sol Dal Bloğu (LBBB) veya Hiperkalemi", "Yeni LBBB + ağrıda Sgarbossa bak; K+ düzeyini dışla!", 30}
        }
    }
}};

} // namespace ekg3ds
