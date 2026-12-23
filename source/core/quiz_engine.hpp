#pragma once

#include "cardio_atlas.hpp"
#include "ecg_catalog.hpp"
#include "ecg_models.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>

namespace ekg3ds {

enum class QuizMode : uint8_t {
    Rhythm    = 0, // Ritim & EKG Tanı (10 Soru)
    CaseExam  = 1, // Klinik Vaka Sınavı (24 Gerçekçi Senaryo)
    DrugExam  = 2, // Kardiyak İlaçlar & Etkileşim Testi (24 Soru)
    Emergency = 3  // Acil Nöbet (90 sn · 3 Can)
};

enum class QuizScope : uint8_t {
    All    = 0, // Tümü (80)
    Rhythm = 1, // Ritim
    Lead12 = 2, // 12-Der
    Wrong  = 3  // Yanlışlarım
};

struct QuizBankItem {
    uint16_t    pattern_id;   // Live ECG shown on Top Screen!
    bool        use_12lead;
    const char* vignette;     // Concise 2-line clinical scenario / prompt
    const char* options[4];   // 4 clear choices
    uint8_t     correct_idx;  // 0..3
    const char* rationale;    // 1 concise clinical explanation
};

// 24 High-Yield Clinical Case Vignettes (Pratik -> Testler -> Klinik Vaka)
inline constexpr size_t kCaseBankSize = 24;
inline constexpr std::array<QuizBankItem, kCaseBankSize> kCaseBank = {{
    {
        61, true, "64E göğüs ağrısı, TA 78/48, boyun veni dolgun, akciğer temiz. İnf ST↑+V1↑!",
        {"IV SF sıvı yükle + PKG", "Dilaltı Nitrat + Morfin", "IV Furosemid 80 mg", "IV Metoprolol 5 mg"},
        0, "Sağ Ventrikül MI: Nitrat önyükü çökertir! IV sıvı yükle ve reperfüzyona al."
    },
    {
        56, false, "26E çarpıntı, TA 86/54. Düzensiz, değişken genişlikli >190/dk taşikardi!",
        {"Senkronize Kardiyoversiyon", "IV Adenozin 6 mg", "IV Verapamil 5 mg", "IV Digoksin yükleme"},
        0, "AF + WPW! AV düğüm blokerleri (Adenozin/Verapamil/Digoksin) VF tetikler -> Şok!"
    },
    {
        43, false, "58K diyaliz kaçırmış, halsiz. Sivri çadır T, PR 250 ms, QRS 144 ms!",
        {"IV Kalsiyum Glukonat %10", "Oral K+ bağlayıcı", "IV Magnezyum Sülfat", "IV Amiodaron 150 mg"},
        0, "Hiperkalemi EKG değişikliğinde İLK adım kalp membranını korumaktır: IV Ca Glukonat!"
    },
    {
        19, false, "71K antibiyotik sonrası senkop, K+ 2.8. Eksen etrafında dönen polimorfik VT!",
        {"IV Magnezyum Sülfat 2 g", "IV Amiodaron 300 mg", "IV Adenozin 6 mg", "IV Atropin 1 mg"},
        0, "Torsades de Pointes'te birincil ilaç IV MgSO4 2 g'dır (Amiodaron QT'yi daha da uzatır!)."
    },
    {
        39, true, "55E 1 saat önce geçen baskıcı göğüs ağrısı. V2-V3 derin simetrik T↓, ağrısız!",
        {"Erken koroner anjiyografi", "Efor (Treadmill) testi", "NSAİİ + taburculuk", "Sadece 24s Holter"},
        0, "Wellens Sendromu = kritik proksimal LAD darlığı! Efor testi YASAK -> erken anjiyo!"
    },
    {
        40, true, "52E aktif göğüs ağrısı. V2-V4 J noktası 2mm ST↓ + dev simetrik T dalgaları!",
        {"Primer PKG (STEMI eşdeğeri)", "Taburcu + poliklinik", "Oral K+ kısıtlaması", "Yalnızca efor testi"},
        0, "de Winter T paterni = akut proksimal LAD tam oklüzyonu (STEMI eşdeğeri!)."
    },
    {
        48, false, "68E Parkinson hastası, monitörde VF benzeri dalga ama konuşuyor, nabız 72!",
        {"Elektrot & kabloyu kontrol et", "Derhal 200 J Defibrilasyon", "IV Adrenalin 1 mg", "IV Amiodaron 300 mg"},
        0, "Gevşek kablo / tremor artefaktı! Şüphede daima önce hastaya ve nabza bak."
    },
    {
        13, false, "32K ani başlayan çarpıntı, TA 118/74, stabil. Düzenli 180/dk dar QRS!",
        {"Modifiye Valsalva -> Adenozin", "200 J asenkron şok", "IV Atropin 1 mg", "IV Lidokain 100 mg"},
        0, "Stabil AVNRT/SVT'de ilk basamak Modifiye Valsalva, yanıt yoksa IV Adenozin 6 mg."
    },
    {
        28, false, "76E baş dönmesi, TA 84/50. P'ler 76/dk, QRS 36/dk ve tamamen bağımsız!",
        {"Transkutanöz Pacemaker", "IV Metoprolol 5 mg", "IV Amiodaron 150 mg", "Yalnızca izlem"},
        0, "3. Derece Tam AV Blok (geniş kaçış) -> Atropine güvenme, derhal pacing uygula!"
    },
    {
        67, true, "24K yüksek doz antidepresan alımı. HR 128, QRS 146 ms, aVR R >3 mm!",
        {"IV Sodyum Bikarbonat", "IV Prokainamid", "IV Verapamil", "IV Flumazenil"},
        0, "TCA toksisitesi (hızlı Na+ bloku) -> Antidot IV NaHCO3 (pH 7.50-7.55 hedefle!)."
    },
    {
        37, true, "61E göğüs ağrısı. V1-V3'te horizontal ST↓ + yüksek geniş R + dik T!",
        {"V7-V9 çek (Posteriyor MI!)", "Normal varyant de", "Yalnızca antasit ver", "Atropin uygula"},
        0, "V1-V3 ST↓ + yüksek R = Posteriyor STEMI ayna görüntüsü! V7-V9 ST↑ doğrular."
    },
    {
        41, true, "29E viral sonrası öne eğilince azalan ağrı. Yaygın konkav ST↑ + PR↓!",
        {"NSAİİ + Kolşisin", "Fibrinolitik + Heparin", "Acil 200 J şok", "IV Adrenalin"},
        0, "Akut Perikardit: NSAİİ + Kolşisin (antikoagülan/trombolitik hemoperikard yapar!)."
    },
    {
        77, true, "54K ani şiddetli baş ağrısı, TA 210/110, HR 52. V2-V6 dev derin T↓ + QT 520!",
        {"Acil Beyin BT (SAK dışla!)", "IV Fibrinolitik + Heparin", "Aspirin + Tikagrelor", "Efor testi"},
        0, "Serebral T + Cushing (HT+bradikardi) = SAK alarmı! Antikoagülan VERMEDEN Beyin BT!"
    },
    {
        73, true, "40E rutin kontrol, şikayeti yok. DI tamamen negatif, aVR(+), V1-V6 NORMAL!",
        {"RA-LA kol kablolarını düzelt", "Acil anjiyografi", "Dekstrokardi tanı koy", "Kalıcı pil tak"},
        0, "DI(-) aVR(+) ama V1-V6 normal R progresyonu = RA-LA kol kablosu ters bağlama!"
    },
    {
        72, true, "49K dispne, TA 82/60, JVD+, kalp sesleri derinden. Düşük voltaj + alternans!",
        {"Acil Perikardiyosentez", "IV Furosemid 80 mg", "IV Beta-bloker", "Kardiyoversiyon"},
        0, "Beck triadı + Elektriksel Alternans = Kardiyak Tamponad! Acil drenaj gerekir."
    },
    {
        55, false, "79K digoksin + furosemid alıyor, bulantı. K+ 3.0. 2:1 bloklu atriyal taşikardi!",
        {"Digoksini kes + K+/Mg++ düzelt", "Digoksin dozunu artır", "IV Adenozin 12 mg", "IV Verapamil"},
        0, "Bloklu AT + hipokalemi klasik Digoksin toksisitesidir! İlacı kes, K+/Mg++ düzelt."
    },
    {
        62, true, "69E bilinen LBBB, 30 dk şiddetli göğüs ağrısı. V5-V6'da +2 mm KONKORDAN ST↑!",
        {"Sgarbossa (+) -> Primer PKG!", "Eski LBBB normali de", "Sadece oral Nitrat", "24 saat bekle"},
        0, "LBBB'de QRS ile aynı yönlü (konkordan) ≥1 mm ST↑ = Sgarbossa Pozitif Akut MI!"
    },
    {
        46, true, "34E 39°C ateşle senkop geçirmiş. V1-V2'de 3 mm kubbeli ST↑ + T negatif!",
        {"Ateşi düşür + Kardiyoloji/ICD", "IV Flekainid başla", "Fibrinolitik ver", "Normal varyant de"},
        0, "Brugada Tip 1: Ateş VF tetikler! Derhal ateş düşür; Na+ blokerleri KONTRENDİKE!"
    },
    {
        50, true, "44K ameliyat sonrası ani dispne, SpO2 %88, HR 118. S1Q3T3 + V1-V3 T↓!",
        {"BT Pulmoner Anjiyo + Heparin", "Yalnızca Nebül Salbutamol", "IV Atropin 1 mg", "Oral Digoksin"},
        0, "Post-op dispne + taşikardi + S1Q3T3 + sağ yüklenme = Pulmoner Emboli!"
    },
    {
        75, true, "19E futbolcu, eforda senkop. Sol alt sternalde Valsalva ile ARTAN üfürüm + hançer Q!",
        {"EKO + Spor yasak + Beta-bloker", "IV Digoksin + Furosemid", "Efor testi yaptır", "IV Nitrogliserin"},
        0, "HKMP: Valsalva ile artan üfürüm + LVH + dar hançer Q -> Beta-bloker, sporu kısıtla!"
    },
    {
        23, false, "70E acilde yanıtsız, nabız YOK. Kablolar sağlam, iki derivasyonda düz çizgi!",
        {"KPR + IV Adrenalin (Şoklama!)", "Derhal 200 J Defibrilasyon", "Senkronize 100 J şok", "IV Amiodaron 300 mg"},
        0, "Asistoli ŞOKLANMAZ! Kesintisiz yüksek kalite KPR + IV Adrenalin 1 mg + 5H/5T!"
    },
    {
        22, false, "58E Anterior STEMI'ye stent takıldıktan 5 dk sonra 74/dk geniş QRS, TA 124/78!",
        {"İzle — Reperfüzyon AIVR'si", "IV Lidokain puşe", "Derhal 200 J şok", "IV Amiodaron yükle"},
        0, "AIVR (50-110/dk) başarılı reperfüzyon işaretidir, benigndir -> antiaritmik VERME!"
    },
    {
        80, true, "66E yaygın göğüs ağrısı, terleme. aVR'de +2.5 mm ST↑ + 7 derivasyonda ST↓!",
        {"Acil Anjiyo (LMCA / 3 Damar!)", "Benign erken repolarizasyon", "IV Verapamil", "Taburcu + NSAİİ"},
        0, "aVR ST↑ + yaygın ST↓ = Sol Ana Koroner (LMCA) uyarısı! Erken anjiyo/KVC planla."
    },
    {
        49, false, "52E soğukta bulunmuş, ateş 29.8°C, HR 44. QRS sonunda deve hörgücü J dalgası!",
        {"Aktif ısıtma (Hipotermi!)", "Primer PKG aktivasyonu", "IV Adenozin 6 mg", "IV Beta-bloker"},
        0, "Osborn J dalgası <32°C hipotermi bulgusudur! Nazik ısıtma yap, VF riskine dikkat."
    }
}};

// 24 High-Yield Cardiac Drugs & Interactions Questions (Pratik -> Testler -> İlaçlar)
inline constexpr size_t kDrugBankSize = 24;
inline constexpr std::array<QuizBankItem, kDrugBankSize> kDrugBank = {{
    {
        56, false, "WPW + Atriyal Fibrilasyon (geniş düzensiz taşikardi) tablosunda HANGİSİ KONTRENDİKE?",
        {"Verapamil / Digoksin / Adenozin", "Senkronize Kardiyoversiyon", "IV Prokainamid", "Defibrilatör hazırlığı"},
        0, "AV düğüm blokerleri tüm uyarıyı Kent yoluna yönlendirip Ventriküler Fibrilasyon tetikler!"
    },
    {
        43, false, "Hiperkalemide geniş QRS görüldüğünde 1-3 dk'da membranı koruyan (K+'yı düşürmeyen) ajan?",
        {"IV Kalsiyum Glukonat %10", "Oral Polistiren Sülfonat", "IV Furosemid", "Sadece İzotonik SF"},
        0, "IV Ca Glukonat eşik potansiyelini yükselterek kalbi korur; sonra İnsülin+Dekstroz verilir."
    },
    {
        19, false, "Uzun QT zemininde Torsades de Pointes geliştiğinde İLK SEÇENEK IV ilaç hangisidir?",
        {"IV Magnezyum Sülfat 2 g", "IV Amiodaron 300 mg", "IV Sotalol", "IV Prokainamid"},
        0, "MgSO4 Faz 2-3 EAD'lerini baskılar; Sınıf Ia ve III antiaritmikler QT'yi daha da uzatır!"
    },
    {
        61, true, "Sağ Ventrikül MI (İnf STEMI + V1↑ + hipotansiyon) hastasında HANGİ İLAÇ YASAKTIR?",
        {"Nitrogliserin (Nitrat)", "IV İzotonik SF", "Aspirin 300 mg", "IV Heparin"},
        0, "Nitrat venodilatasyonla önyükü düşürür ve önyüke bağımlı sağ ventrikülü şoka sokar!"
    },
    {
        67, true, "TCA aşırı dozunda QRS >100 ms ve aVR'de R >3 mm saptandığında özgül antidot nedir?",
        {"IV Sodyum Bikarbonat", "IV Atropin", "IV Flekainid", "IV Adenozin"},
        0, "IV NaHCO3 kanı alkalize eder ve Na+ yükleyerek hızlı Na+ kanal blokajını çözer."
    },
    {
        3, false, "Septik şokta (SVR çok düşük, sıcak şok) sıvı sonrası İLK SEÇENEK vazopressör?",
        {"Noradrenalin", "Dopamin", "Nitrogliserin", "Dobutamin tek başına"},
        0, "Noradrenalin (Alfa-1 > Beta-1) az aritmi riskiyle SVR ve MAP'ı en güvenilir yükseltir."
    },
    {
        34, true, "Kardiyojenik şokta (düşük EF, yüksek PCWP, soğuk şok) kontraktiliteyi artıran inotrop?",
        {"Dobutamin (Beta-1)", "Beta-Bloker", "Verapamil", "Nitroprussid tek başına"},
        0, "Dobutamin Beta-1 üzerinden inotropi ve CO'yu artırır (ağır hipotansiyonda +Noradrenalin)."
    },
    {
        13, false, "AVNRT / SVT'yi AV düğümde A1 reseptörüyle 6-10 saniyede kıran hızlı IV ilaç?",
        {"Adenozin 6 mg hızlı puşe", "Digoksin", "Atropin 1 mg", "Lidokain"},
        0, "Adenozin A1 -> IK-ACh açar, AV düğümü geçici durdurur (yarı ömür <10 sn -> hızlı puşe!)."
    },
    {
        45, false, "Hangi elektrolit bozukluğu Digoksinin Na+/K+-ATPaz'a bağlanmasını artırıp toksisite yapar?",
        {"Hipokalemi (K+ düşüklüğü)", "Hipernatremi", "Hiperkloremik asidoz", "Hafif hiperkalsemi yokluğu"},
        0, "K+ ve Digoksin aynı bağlanma yeri için yarışır -> Hipokalemide Digoksin toksisitesi patlar!"
    },
    {
        34, true, "CAST çalışmasına göre geçirilmiş MI / yapısal kalp hastalığında KONTRENDİKE ilaç sınıfı?",
        {"Sınıf Ic (Flekainid / Propafenon)", "Beta-Bloker (Metoprolol)", "ACE İnhibitörü", "Aspirin"},
        0, "Sınıf Ic (güçlü Na+ bloku) iskemik/skarlı miyokardda mortalite ve VT riskini artırır!"
    },
    {
        26, false, "Mobitz Tip II veya geniş QRS'li 3. Derece AV Blokta neden Atropine güvenilmez?",
        {"Blok infranodaldir (vagal etkisiz)", "PR'yi çok kısaltır", "QT'yi 600 ms yapar", "Tansiyonu 240'a çıkarır"},
        0, "Atropin sadece SA/AV düğümdeki vagal tonusu kaldırır; His-Purkinje bloğunda ETKİSİZDİR!"
    },
    {
        1, false, "Akut Aort Diseksiyonunda (TA 210/115, HR 104) İLK verilmesi gereken IV ilaç grubu?",
        {"IV Beta-Bloker (Esmolol/Labetalol)", "Sadece IV Nitroprussid", "IV Heparin", "IV Dobutamin"},
        0, "Önce Beta-Bloker ile HR <60 ve dP/dt düşürülür; tek vazodilatatör refleks taşikardiyle yırtığı büyütür!"
    },
    {
        52, false, "Aşağıdaki antiaritmiklerden hangisi başlıca IKr (K+) blokajı ile Faz 3 ve QT'yi uzatır?",
        {"Amiodaron (Sınıf III)", "Lidokain (Sınıf Ib)", "Atropin", "Adenozin"},
        0, "Sınıf III ajanlar (Amiodaron, Sotalol, İbutilid) K+ çıkışını bloke ederek Faz 3 ve QTc'yi uzatır."
    },
    {
        44, false, "EKG'de düzleşmiş T ve belirgin U dalgasına (hipokalemi) en sık yol açan ilaç grubu?",
        {"Loop / Tiyazid Diüretikler", "ACE İnhibitörleri", "Spironolakton", "Beta-Blokerler"},
        0, "Furosemid ve Tiyazidler böbrekten K+ ve Mg++ kaybettirir -> U dalgası ve Torsades riski!"
    },
    {
        43, false, "Kronik KKY hastasında ACEi/ARB + Spironolakton kombinasyonu hangi EKG riskini artırır?",
        {"Hiperkalemi (Sivri T -> geniş QRS)", "Hipokalemi (U dalgası)", "Kısa QT sendromu", "Sinüs taşikardisi"},
        0, "İkisi de aldosteron eksenini baskılayıp K+ tutar -> serum K+ ve kreatinin sık izlenmelidir!"
    },
    {
        75, true, "HKMP (obstrüktif) hastasında çıkış yolu darlığını AZALTMAK için ilk tercih ilaç?",
        {"Beta-Bloker veya Verapamil", "Digoksin", "Nitrogliserin", "Furosemid"},
        0, "Negatif inotroplar (Beta-bloker/Verapamil) LV dolumunu artırıp darlığı gevşetir; vazodilatatör/digoksin kötüleştirir!"
    },
    {
        68, false, "Orta-ağır romatizmal Mitral Darlık + Atriyal Fibrilasyonda hangi antikoagülan ZORUNLUDUR?",
        {"Varfarin (INR 2-3)", "Sadece Aspirin", "Sadece Klopidogrel", "Antikoagülan gerekmez"},
        0, "Orta-ağır Mitral Darlık ve mekanik kapaklarda DOAC'lar kontrendikedir -> kesinlikle Varfarin!"
    },
    {
        38, true, "Son 12 saat içinde Sildenafil (PDE-5 inhibitörü) alan göğüs ağrılı hastada hangisi YASAK?",
        {"Nitrogliserin (Nitrat)", "Aspirin", "Oksijen", "IV Heparin"},
        0, "Nitrat + PDE-5 inhibitörü cGMP birikimiyle dirençli, ölümcül hipotansiyon yapar!"
    },
    {
        18, false, "Şoklanabilir Kardiyak Arrestte (VF/pVT) 3. şok sonrası verilen birincil antiaritmik?",
        {"IV Amiodaron 300 mg", "IV Verapamil 10 mg", "IV Atropin 3 mg", "IV Digoksin"},
        0, "ACLS: 3. şok sonrası dirençli VF/pVT'de IV Amiodaron 300 mg (veya Lidokain 1-1.5 mg/kg)."
    },
    {
        46, true, "Brugada Tip 1 paternini maskeleyip açığa çıkarabilen ve hastada KAÇINILMASI gereken ilaç?",
        {"Sınıf Ic (Flekainid/Ajmalin) & TCA", "Parasetamol (Ateş düşürücü)", "IV İzotonik SF", "Oksijen"},
        0, "Na+ kanal blokerleri Brugada Tip 1'i ağırlaştırıp VF tetikler; ateşi mutlaka hızla düşür!"
    },
    {
        41, true, "Akut viral Perikarditte rekürrensi yarı yarıya azaltmak için NSAİİ'ye ne eklenir?",
        {"Kolşisin (3 ay)", "Varfarin", "Fibrinolitik", "Digoksin"},
        0, "NSAİİ + Kolşisin akut perikarditin standart tedavisidir; antikoagülan hemoperikard yapar."
    },
    {
        1, false, "Sodyum Nitroprussid uzun süre yüksek dozda verilirse hangi özgül toksisite gelişir?",
        {"Siyanür / Laktik Asidoz", "Hipotiroidi", "Pulmoner fibrozis", "Anjiyoödem"},
        0, "Nitroprussid siyanür salar -> bilinç değişikliği ve açıklanamayan laktik asidozda hemen kes!"
    },
    {
        35, true, "Akut STEMI'de acil serviste ilk 10 dakikada çiğnetilerek verilen mortalite düşürücü ilaç?",
        {"Aspirin 160-300 mg", "Oral Amiodaron", "Oral Digoksin", "Oral Furosemid"},
        0, "Aspirin COX-1 inhibisyonuyla STEMI mortalitesini ~%23 azaltan ilk temel tedavidir."
    },
    {
        8, false, "2:1 Atriyal Flatter (~150/dk) ile SVT ayrımında AV bloğu geçici artırıp F'yi gösteren ilaç?",
        {"IV Adenozin", "IV Atropin", "IV Adrenalin", "IV Dobutamin"},
        0, "Adenozin AV iletimi saniyelerlüğüne keser: SVT biter, Flatterde 300/dk testere dişi F görünür!"
    }
}};

struct QuizQuestion {
    uint16_t                correct_id   = 1;
    std::array<uint16_t, 4> option_ids   = {1, 2, 3, 4};
    int                     correct_slot = 0;
    bool                    force_12lead = false;
    // Bank-based question (CaseExam / DrugExam)
    int                     bank_idx     = -1;
    std::array<int, 4>      bank_opt_map = {0, 1, 2, 3};
};

struct QuizSession {
    QuizMode  mode            = QuizMode::Rhythm;
    QuizScope scope           = QuizScope::All;
    bool      active          = false;
    bool      finished        = false;
    bool      answered        = false;
    int       picked_slot     = -1;

    int       question_num    = 0;
    int       total_questions = 10;
    uint32_t  score           = 0;
    uint32_t  correct_count   = 0;
    uint32_t  combo           = 0;
    int       lives           = 3;
    int       time_left_sec   = 90;
    uint32_t  rng_state       = 0xC0FFEE17u;

    QuizQuestion          current{};
    std::vector<uint16_t> recent_ids;

    uint32_t next_rand() noexcept {
        uint32_t x = rng_state ? rng_state : 0x12345678u;
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        rng_state = x;
        return x;
    }

    const QuizBankItem* current_bank_item() const noexcept {
        if (current.bank_idx < 0) return nullptr;
        if (mode == QuizMode::CaseExam) return &kCaseBank[static_cast<size_t>(current.bank_idx) % kCaseBankSize];
        if (mode == QuizMode::DrugExam) return &kDrugBank[static_cast<size_t>(current.bank_idx) % kDrugBankSize];
        return nullptr;
    }

    std::vector<uint16_t> build_pool(const UserStats& stats) const {
        std::vector<uint16_t> pool;
        for (const auto& p : kEcgCatalog) {
            if (mode == QuizMode::Emergency && p.urgency != Urgency::Critical) continue;
            if (scope == QuizScope::Lead12 && !p.prefer_12lead) continue;
            if (scope == QuizScope::Rhythm && p.prefer_12lead) continue;
            if (scope == QuizScope::Wrong) {
                const auto* st = stats.find(p.id);
                if (!st || st->wrong == 0 || st->wrong < st->correct) continue;
            }
            pool.push_back(p.id);
        }
        if (pool.empty()) {
            for (const auto& p : kEcgCatalog) {
                if (mode == QuizMode::Emergency && p.urgency != Urgency::Critical) continue;
                pool.push_back(p.id);
            }
        }
        return pool;
    }

    void generate_next_question(const UserStats& stats) {
        if (mode == QuizMode::CaseExam || mode == QuizMode::DrugExam) {
            size_t bsize = (mode == QuizMode::CaseExam) ? kCaseBankSize : kDrugBankSize;
            std::vector<uint16_t> cands;
            for (size_t i = 0; i < bsize; ++i) {
                if (std::find(recent_ids.begin(), recent_ids.end(), static_cast<uint16_t>(i)) == recent_ids.end())
                    cands.push_back(static_cast<uint16_t>(i));
            }
            if (cands.empty()) { recent_ids.clear(); for (size_t i = 0; i < bsize; ++i) cands.push_back(static_cast<uint16_t>(i)); }
            uint16_t bidx = cands[next_rand() % cands.size()];
            recent_ids.push_back(bidx);
            if (recent_ids.size() > 16) recent_ids.erase(recent_ids.begin());

            const QuizBankItem& item = (mode == QuizMode::CaseExam) ? kCaseBank[bidx] : kDrugBank[bidx];
            QuizQuestion q{};
            q.correct_id   = item.pattern_id;
            q.force_12lead = item.use_12lead;
            q.bank_idx     = static_cast<int>(bidx);
            q.bank_opt_map = {0, 1, 2, 3};
            for (int i = 3; i > 0; --i) {
                int j = static_cast<int>(next_rand() % static_cast<uint32_t>(i + 1));
                std::swap(q.bank_opt_map[static_cast<size_t>(i)], q.bank_opt_map[static_cast<size_t>(j)]);
            }
            for (int i = 0; i < 4; ++i) {
                if (q.bank_opt_map[static_cast<size_t>(i)] == static_cast<int>(item.correct_idx)) q.correct_slot = i;
            }
            current     = q;
            answered    = false;
            picked_slot = -1;
            ++question_num;
            return;
        }

        auto pool = build_pool(stats);
        std::vector<uint16_t> cands;
        for (uint16_t id : pool) {
            if (std::find(recent_ids.begin(), recent_ids.end(), id) == recent_ids.end()) cands.push_back(id);
        }
        if (cands.empty()) { recent_ids.clear(); cands = pool; }

        uint16_t ans_id = cands[next_rand() % cands.size()];
        recent_ids.push_back(ans_id);
        if (recent_ids.size() > 14) recent_ids.erase(recent_ids.begin());

        const EcgPattern* pat = find_pattern_by_id(ans_id);
        if (!pat) pat = &kEcgCatalog[0];

        QuizQuestion q{};
        q.correct_id   = pat->id;
        q.force_12lead = (scope == QuizScope::Lead12) || pat->prefer_12lead;
        q.bank_idx     = -1;

        std::vector<uint16_t> opts;
        opts.push_back(pat->id);
        for (int i = 0; i < 3; ++i) {
            uint16_t d = pat->distractors[i];
            if (find_pattern_by_id(d) && std::find(opts.begin(), opts.end(), d) == opts.end()) opts.push_back(d);
        }
        while (opts.size() < 4) {
            uint16_t rnd = kEcgCatalog[next_rand() % kCatalogSize].id;
            if (std::find(opts.begin(), opts.end(), rnd) == opts.end()) opts.push_back(rnd);
        }
        for (int i = 3; i > 0; --i) {
            int j = static_cast<int>(next_rand() % static_cast<uint32_t>(i + 1));
            std::swap(opts[static_cast<size_t>(i)], opts[static_cast<size_t>(j)]);
        }
        for (int i = 0; i < 4; ++i) {
            q.option_ids[static_cast<size_t>(i)] = opts[static_cast<size_t>(i)];
            if (opts[static_cast<size_t>(i)] == pat->id) q.correct_slot = i;
        }

        current     = q;
        answered    = false;
        picked_slot = -1;
        ++question_num;
    }

    void start(QuizMode m, QuizScope sc, uint32_t seed, const UserStats& stats) {
        mode            = m;
        scope           = sc;
        active          = true;
        finished        = false;
        answered        = false;
        picked_slot     = -1;
        question_num    = 0;
        total_questions = (m == QuizMode::Emergency) ? 999 : 10;
        score           = 0;
        correct_count   = 0;
        combo           = 0;
        lives           = 3;
        time_left_sec   = 90;
        rng_state       = seed ? seed : 0xA5A55A5Au;
        recent_ids.clear();
        generate_next_question(stats);
    }

    bool submit(int slot, UserStats& stats) {
        if (!active || finished || answered || slot < 0 || slot > 3) return false;
        answered    = true;
        picked_slot = slot;
        bool ok     = (slot == current.correct_slot);
        stats.record_answer(current.correct_id, ok);

        if (ok) {
            ++correct_count;
            ++combo;
            score += 100u + (combo > 1 ? (combo - 1u) * 25u : 0u);
            if (mode == QuizMode::Emergency && score > stats.best_arcade_score) {
                stats.best_arcade_score = score;
            }
        } else {
            combo = 0;
            if (mode == QuizMode::Emergency) {
                --lives;
                if (lives <= 0) finished = true;
            }
        }
        return ok;
    }

    void advance(const UserStats& stats) {
        if (!active || finished) return;
        if (mode != QuizMode::Emergency && question_num >= total_questions) { finished = true; return; }
        if (mode == QuizMode::Emergency && (lives <= 0 || time_left_sec <= 0)) { finished = true; return; }
        generate_next_question(stats);
    }

    bool tick_emergency_second() noexcept {
        if (!active || finished || mode != QuizMode::Emergency || answered) return false;
        if (time_left_sec > 0) --time_left_sec;
        if (time_left_sec <= 0) { finished = true; return true; }
        return false;
    }
};

enum class SearchKind : uint8_t {
    Ecg   = 0,
    Atlas = 1,
    Drug  = 2
};

struct SearchHit {
    SearchKind  kind  = SearchKind::Ecg;
    size_t      index = 0;
    const char* title = "";
    const char* sub   = "";
};

namespace search {

inline std::string fold_tr(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            out.push_back(c == 'I' ? 'i' : static_cast<char>(std::tolower(c)));
        } else if (i + 1 < s.size()) {
            unsigned char n = static_cast<unsigned char>(s[i + 1]);
            if (c == 0xC4 && (n == 0xB0 || n == 0xB1)) { out.push_back('i'); ++i; }
            else if (c == 0xC3 && (n == 0x87 || n == 0xA7)) { out += "\xC3\xA7"; ++i; }
            else if (c == 0xC4 && (n == 0x9E || n == 0x9F)) { out += "\xC4\x9F"; ++i; }
            else if (c == 0xC3 && (n == 0x96 || n == 0xB6)) { out += "\xC3\xB6"; ++i; }
            else if (c == 0xC5 && (n == 0x9E || n == 0x9F)) { out += "\xC5\x9F"; ++i; }
            else if (c == 0xC3 && (n == 0x9C || n == 0xBC)) { out += "\xC3\xBC"; ++i; }
            else { out.push_back(static_cast<char>(c)); }
        } else {
            out.push_back(static_cast<char>(c));
        }
    }
    return out;
}

inline std::vector<SearchHit> query_all(const std::string& raw_query) {
    std::vector<SearchHit> hits;
    std::string needle = fold_tr(raw_query);
    while (!needle.empty() && needle.front() == ' ') needle.erase(0, 1);
    while (!needle.empty() && needle.back() == ' ') needle.pop_back();
    if (needle.empty()) return hits;

    for (size_t i = 0; i < kCatalogSize; ++i) {
        const auto& p = kEcgCatalog[i];
        if (fold_tr(p.name_tr).find(needle) != std::string::npos ||
            fold_tr(p.short_code).find(needle) != std::string::npos ||
            fold_tr(p.criteria).find(needle) != std::string::npos ||
            fold_tr(p.mechanism).find(needle) != std::string::npos ||
            fold_tr(category_name_tr(p.category)).find(needle) != std::string::npos) {
            hits.push_back(SearchHit{SearchKind::Ecg, i, p.name_tr, p.criteria});
        }
    }
    for (size_t i = 0; i < kDrugCount; ++i) {
        const auto& d = kDrugCards[i];
        if (fold_tr(d.name).find(needle) != std::string::npos ||
            fold_tr(d.cls).find(needle) != std::string::npos ||
            fold_tr(d.ecg_effect).find(needle) != std::string::npos) {
            hits.push_back(SearchHit{SearchKind::Drug, i, d.name, d.cls});
        }
    }
    for (size_t i = 0; i < kAtlasTopicCount; ++i) {
        const auto& a = kAtlasTopics[i];
        if (fold_tr(a.title).find(needle) != std::string::npos ||
            fold_tr(a.subtitle).find(needle) != std::string::npos ||
            fold_tr(a.badge).find(needle) != std::string::npos) {
            hits.push_back(SearchHit{SearchKind::Atlas, i, a.title, a.subtitle});
        }
    }
    if (hits.size() > 40) hits.resize(40);
    return hits;
}

} // namespace search
} // namespace ekg3ds
