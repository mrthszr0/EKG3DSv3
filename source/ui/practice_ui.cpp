#include "app_ui.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <ctime>
#include <string>

#ifdef __3DS__
#include <3ds.h>
#else
#define KEY_A      (1u << 0)
#define KEY_B      (1u << 1)
#define KEY_SELECT (1u << 2)
#define KEY_START  (1u << 3)
#define KEY_DRIGHT (1u << 4)
#define KEY_DLEFT  (1u << 5)
#define KEY_DUP    (1u << 6)
#define KEY_DDOWN  (1u << 7)
#define KEY_R      (1u << 8)
#define KEY_L      (1u << 9)
#define KEY_X      (1u << 10)
#define KEY_Y      (1u << 11)
#endif

namespace ekg3ds {
namespace app_ui {

namespace {

struct ProbeTarget {
    const char* name;
    const char* iec_color;
    const char* rule;
    const char* error_tip;
    int         tx;
    int         ty;
    Color       clr;
};

static constexpr ProbeTarget kStdProbes[10] = {
    {"RA (Sağ Kol)",  "Kırmızı (IEC)", "Sağ omuz / sağ bilek (ekstremite).",          "RA-LA tersse DI negatif, aVR pozitif olur!",    30,  82, Color::hex(0xE84C5A)},
    {"LA (Sol Kol)",  "Sarı (IEC)",    "Sol omuz / sol bilek (ekstremite).",           "RA-LA tersse yalancı dekstrokardi oluşur!",    142,  82, Color::hex(0xF0C846)},
    {"RL (Sağ Bacak)","Siyah (IEC)",   "Sağ alt kadran / sağ ayak bileği (toprak).",   "Toprak kablosu 50 Hz paraziti engeller.",       56, 188, Color::hex(0x465260)},
    {"LL (Sol Bacak)","Yeşil (IEC)",   "Sol alt kadran / sol ayak bileği (+ aVF).",    "Alt derivasyonlar (II-III-aVF) sol bacaktan!", 116, 188, Color::hex(0x38C678)},
    {"V1",            "Kırmızı",       "4. İKA, sternumun SAĞ kenarı.",                "V1 çok yukarıda (2. İKA) yalancı Brugada/rSr'!",74, 116, Color::hex(0xE84C5A)},
    {"V2",            "Sarı",          "4. İKA, sternumun SOL kenarı.",                "V2 4. İKA sol sternal kenarda olmalıdır.",      98, 116, Color::hex(0xF0C846)},
    {"V4",            "Kahverengi",    "Önce V4: 5. İKA, sol MİDKLAVİKÜLER hat.",      "V4, 5. İKA midklaviküler kesişimindedir.",     108, 130, Color::hex(0xA66E44)},
    {"V3",            "Yeşil",         "V2 ile V4 arasındaki tam orta nokta.",         "V3 her zaman V2 ve V4'ün tam ortasındadır.",   103, 123, Color::hex(0x38C678)},
    {"V5",            "Siyah",         "V4 ile AYNI yatay hiza, ÖN aksiller hat.",     "V5, 5. İKA değil V4'ün yatay hizasındadır!",   121, 130, Color::hex(0x465260)},
    {"V6",            "Mor",           "V4-V5 ile AYNI yatay hiza, ORTA aksiller hat.","V6, orta aksiller hatta V4 ile aynı hizadadır!",132,130, Color::hex(0x9E64D8)}
};

static constexpr ProbeTarget kSpecProbes[4] = {
    {"V4R (Sağ EKG)",  "Kahverengi",  "Sağ 5. İKA, SAĞ midklaviküler hat (RV MI!).",  "V4'ün sağ göğüsteki tam ayna noktasıdır!",      64, 130, Color::hex(0xE84C5A)},
    {"V7 (Posteriyor)","Sol Sırt",    "5. İKA, sol POSTERİOR aksiller hat (sırt).",   "V7, V4 hizasında sol arka aksiller hattadır.",  48, 130, Color::hex(0x4CD9EE)},
    {"V8 (Posteriyor)","Sol Skapula", "5. İKA, sol ORTA SKAPULAR (kürek) hat.",       "V8, sol kürek kemiği alt ucu hizasındadır.",    65, 130, Color::hex(0xF0C846)},
    {"V9 (Posteriyor)","Paraspinal",  "5. İKA, sol PARASPİNAL (omurga sol kenarı).",  "V9, omurganın hemen sol kenarındadır!",         80, 130, Color::hex(0x9E64D8)}
};

struct CodeScenario {
    const char* title;
    const char* intro;
    uint16_t    pattern_id;
    bool        has_pulse;
    const char* pulse_msg;
    int         correct_action;
    const char* win_msg;
};

static constexpr CodeScenario kCodeScenarios[6] = {
    {
        "Mavi Kod #1 — Ani Arrest", "62E acilde bilinçsiz yere yığıldı! Monitörde kaba kaotik dalga!",
        20, false, "KAROTİS NABIZ YOK! (Şoklanabilir Arrest — Kaba VF!)", 0,
        "✓ 200 J BİFAZİK ŞOK + KPR! Kaba VF'de en erken defibrilasyon hayat kurtarır!"
    },
    {
        "Mavi Kod #2 — Anstabil Taşikardi", "54K çarpıntı, TA 74/46, terli ve konfüze! Düzenli 176/dk dar QRS!",
        13, true, "ZAYIF NABIZ VAR (176/dk) — ANSTABİL SVT!", 1,
        "✓ SYNC AÇIK + SENKRONİZE KARDİYOVERSİYON! R-on-T'yi önlemek için SYNC şarttır!"
    },
    {
        "Mavi Kod #3 — Düz Çizgi", "71E yoğun bakımda yanıtsız, monitörde düz çizgi!",
        23, false, "KAROTİS NABIZ YOK — ASİSTOLİ (Şoklanamaz Ritim!)", 3,
        "✓ ŞOKLAMADAN KPR + IV ADRENALİN 1 mg! Asistoli şoklanmaz, 5H/5T araştır!"
    },
    {
        "Mavi Kod #4 — Kritik Bradikardi", "78E senkop, TA 76/44! P'ler 76/dk, geniş QRS 36/dk bağımsız!",
        28, true, "YAVAŞ NABIZ VAR (36/dk) — 3. DERECE TAM AV BLOK!", 2,
        "✓ TRANSKUTANÖZ PACING BAŞLATILDI! İnfranodal tam blokta Atropine güvenme!"
    },
    {
        "Mavi Kod #5 — Monitör Tuzağı!", "66E servis odası monitöründe VF alarmı çalıyor!",
        48, true, "HASTA KONUŞUYOR VE NABIZ 72/dk DÜZENLİ! (Gevşek Kablo!)", 4,
        "✓ KABLO DÜZELTİLDİ! Önce hastayı/nabzı kontrol etmeseydin sağlıklı hastayı şoklayacaktın!"
    },
    {
        "Mavi Kod #6 — Nabızsız VT", "59E eski MI öyküsü, ani bilinç kaybı! Düzenli 174/dk geniş QRS!",
        18, false, "KAROTİS NABIZ YOK! (Nabızsız Monomorfik VT = VF gibi ŞOKLA!)", 0,
        "✓ 200 J DEFİBRİLASYON + KPR! Nabızsız VT'de SYNC aranmaz, derhal şokla!"
    }
};

struct StethoCase {
    const char* name;
    const char* focus_name;
    const char* clue;
    MurmurType  murmur;
    int         fx;
    int         fy;
};

static constexpr StethoCase kStethoCases[6] = {
    {"Aort Darlığı (AD)",        "Sağ 2. İKA (Aort Odağı)",    "Sistolik elmas (kreşendo-dekreşendo) -> Karotise yayılır!", MurmurType::AorticStenosis,  74,  90},
    {"Aort Yetmezliği (AY)",     "Sol 3. İKA (Erb Noktası)",   "S2 sonrası erken diyastolik dekreşendo üfürüm!",           MurmurType::AorticRegurg,    98, 104},
    {"Mitral Darlık (MD)",       "Apeks (Sol 5. İKA Midklav.)","Sert S1 + Açılma Sesi (OS) + diyastolik rulman!",          MurmurType::MitralStenosis, 112, 130},
    {"Mitral Yetmezlik (MY)",    "Apeks -> Sol Koltukaltı",    "S1'i örten holosistolik üfürüm -> Sol aksillaya yayılır!", MurmurType::MitralRegurg,   114, 132},
    {"Triküspit Yetmezliği (TY)","Sol 4-5. İKA Sternal Kenar", "Holosistolik üfürüm; inspiryumda artar (Carvallo+)!",      MurmurType::TricuspidRegurg, 96, 122},
    {"HKMP Üfürümü",             "Sol Alt Sternal Kenar",      "Sistolik elmas; karotise yayılmaz, Valsalva ile ARTAR!",   MurmurType::HkmpMurmur,      96, 116}
};

struct StabCase {
    const char* name;
    HemoPreset  preset;
    int         min_map;
    int         max_map;
    int         max_sbp;
};

static constexpr StabCase kStabCases[5] = {
    {"Septik Şok (Sıcak Şok)",    HemoPreset::SepticShock,        65, 105, 155},
    {"Sağ Ventrikül MI Şoku",     HemoPreset::RvInfarct,          65, 105, 155},
    {"Kardiyojenik Şok",          HemoPreset::CardiogenicShock,   65, 105, 155},
    {"Hipovolemik Şok",           HemoPreset::HypovolemicShock,   65, 105, 155},
    {"Hipertansif Acil (Kriz)",   HemoPreset::HypertensiveCrisis, 75, 112, 156}
};

void init_electrode(UiContext& ctx, bool special) {
    auto& e = ctx.elec_sim;
    e = ElectrodeSim{};
    e.special_set = special;
    e.cur_x = 86;
    e.cur_y = 116;
    e.show_hints = true;
    e.feedback = special ? "Sağ V4R ve sırt V7-V9 noktalarını yerleştir!"
                         : "IEC renklerine göre 10 standart probu hasta üzerine koy!";
}

void init_code_blue(UiContext& ctx, int idx) {
    auto& c = ctx.code_sim;
    c = CodeBlueSim{};
    c.scenario_idx = idx % 6;
    c.feedback = kCodeScenarios[c.scenario_idx].intro;
}

void init_stetho(UiContext& ctx, int idx) {
    auto& s = ctx.stetho_sim;
    int sc = s.score, tot = s.total;
    s = StethoSim{};
    s.case_idx = idx % 6;
    s.score = sc;
    s.total = tot;
    s.cur_x = 88;
    s.cur_y = 108;
    s.feedback = "Stetoskopu 4 odakta gezdir, üfürümün en net yerini bul ve Tanı Koy!";
}

void init_stabilize(UiContext& ctx, int idx) {
    auto& st = ctx.stab_sim;
    st = StabilizeSim{};
    st.case_idx   = idx % 5;
    st.moves_left = 3;
    engine::apply_hemo_preset(st.hemo, kStabCases[st.case_idx].preset);
    st.feedback = "";
}

} // namespace

void launch_hands_on(UiContext& ctx, HandsOnMode mode) {
    ctx.active_tab   = MainTab::Practice;
    ctx.practice_sub = PracticeSub::HandsOn;
    ctx.hands_on     = mode;
    ctx.quiz.active  = false;
    ctx.frozen       = false;
    if (mode == HandsOnMode::Electrode)   init_electrode(ctx, false);
    if (mode == HandsOnMode::CodeBlue)    init_code_blue(ctx, 0);
    if (mode == HandsOnMode::Stethoscope) init_stetho(ctx, 0);
    if (mode == HandsOnMode::Stabilize)   init_stabilize(ctx, 0);
}

void render_practice_top(const UiContext& ctx, const ThemeTokens& t) {
    if (ctx.hands_on == HandsOnMode::Electrode) {
        const auto& e = ctx.elec_sim;
        int total = e.special_set ? 4 : 10;
        const ProbeTarget& tgt = e.special_set ? kSpecProbes[std::min(e.step, 3)] : kStdProbes[std::min(e.step, 9)];

        const EcgPattern& demo = (e.last_wrong && !e.special_set && e.step <= 1) ? *find_pattern_by_id(73) : kEcgCatalog[0];
        LeadId ld = (e.last_wrong && !e.special_set && e.step <= 1) ? LeadId::aVR : LeadId::II;
        render_single_strip_public(ctx, demo, ld, 0.0, 4.2, ArtifactMode::Clean, 8, 28, 384, 108, t, false, false, false);

        ui::draw_card(8, 140, 384, 94, e.finished ? t.ok : (e.last_wrong ? t.danger : t.accent), t.surface, t.bg);
        if (e.finished) {
            char done[72];
            std::snprintf(done, sizeof(done), "✓ TAMAMLANDI!  Doğru: %d/%d  (Toplam Deneme: %d)", e.correct, total, e.attempts);
            font::draw_line(done, 200.0f, 152.0f, 0.68f, true, t.ok, font::Align::Center, 368.0f);
            font::draw_line("Harika! Doğru elektrot yerleşimi güvenilir 12-derivasyonun temelidir.",
                            200.0f, 178.0f, 0.54f, false, t.text_secondary, font::Align::Center, 368.0f);
            font::draw_line("A: Özel V4R/V7-V9 veya Standart Seti Değiştir  ·  B: Menü",
                            200.0f, 204.0f, 0.50f, true, t.accent, font::Align::Center, 368.0f);
        } else {
            ui::fill_circle(26, 158, 9, tgt.clr);
            char hdr[72];
            std::snprintf(hdr, sizeof(hdr), "Sıradaki Prob (%d/%d): %s  [%s]", e.step + 1, total, tgt.name, tgt.iec_color);
            font::draw_line(hdr, 42.0f, 150.0f, 0.60f, true, t.text_primary, font::Align::Left, 342.0f);
            font::draw_line(tgt.rule, 16.0f, 174.0f, 0.54f, true, t.accent, font::Align::Left, 368.0f);
            font::draw_line(e.feedback.c_str(), 16.0f, 194.0f, 0.50f, e.last_wrong,
                            e.last_wrong ? t.danger : t.text_secondary, font::Align::Left, 368.0f);
            font::draw_line("Alt ekranda doğru noktaya dokun veya Circle Pad/D-Pad + A ile yapıştır!",
                            16.0f, 214.0f, 0.46f, false, t.text_muted, font::Align::Left, 368.0f);
        }
        return;
    }

    if (ctx.hands_on == HandsOnMode::CodeBlue) {
        const auto& c = ctx.code_sim;
        const auto& sc = kCodeScenarios[c.scenario_idx % 6];
        const EcgPattern& pat = (c.resolved && c.success) ? kEcgCatalog[0] : *find_pattern_by_id(sc.pattern_id);

        if (c.shock_flash > 0) {
            ui::fill_rect(8, 28, 384, 158, Color::hex(0xFFFFFF));
            font::draw_line("!!! 200 J ŞOK VERİLDİ! !!!", 200.0f, 96.0f, 0.90f, true, t.danger, font::Align::Center, 360.0f);
        } else {
            render_single_strip_public(ctx, pat, LeadId::II, 0.0, 4.2, ArtifactMode::Clean, 8, 28, 384, 158, t, false, false, false);
            if (c.sync_on) {
                ui::draw_card(90, 32, 66, 16, t.warn, t.warn, t.ecg_bg);
                font::draw_line("SYNC AÇIK", 123.0f, 34.0f, 0.46f, true, theme::ink_on_accent(t.mode), font::Align::Center, 62.0f);
            }
            if (c.charged) {
                ui::draw_card(162, 32, 118, 16, t.danger, t.danger, t.ecg_bg);
                font::draw_line("200 J HAZIR (L+R)!", 221.0f, 34.0f, 0.46f, true, Color::hex(0xFFFFFF), font::Align::Center, 114.0f);
            } else if (c.charge_frames > 0) {
                ui::draw_card(162, 32, 118, 16, t.warn, t.surface, t.ecg_bg);
                font::draw_line("ŞARJ OLUYOR...", 221.0f, 34.0f, 0.46f, true, t.warn, font::Align::Center, 114.0f);
            }
            if (c.pacing_on) {
                ui::draw_card(90, 32, 92, 16, t.ok, t.ok, t.ecg_bg);
                font::draw_line("PACING 70/dk", 136.0f, 34.0f, 0.46f, true, theme::ink_on_accent(t.mode), font::Align::Center, 88.0f);
            }
        }

        Color bdr = c.resolved ? (c.success ? t.ok : t.danger) : t.danger;
        ui::draw_card(8, 190, 384, 44, bdr, t.surface, t.bg);
        font::draw_line(sc.title, 16.0f, 194.0f, 0.58f, true, bdr, font::Align::Left, 240.0f);
        font::draw_line(c.pulse_checked ? "Nabız Kontrol ✓" : "Nabız Bakılmadı!", 384.0f, 195.0f, 0.50f, true,
                        c.pulse_checked ? t.ok : t.warn, font::Align::Right, 136.0f);
        font::draw_line(c.feedback.c_str(), 16.0f, 213.0f, 0.50f, c.resolved,
                        c.resolved ? (c.success ? t.ok : t.danger) : t.text_secondary, font::Align::Left, 368.0f);
        return;
    }

    if (ctx.hands_on == HandsOnMode::Stethoscope) {
        const auto& s = ctx.stetho_sim;
        const auto& sc = kStethoCases[s.case_idx % 6];
        char hdr[72];
        if (s.answered) {
            std::snprintf(hdr, sizeof(hdr), "%s %s (%s)", s.correct ? "✓ DOĞRU:" : "✕ DOĞRU TANI:", sc.name, sc.focus_name);
        } else {
            int sig_pct = static_cast<int>(std::lround(s.proximity * 100.0f));
            std::snprintf(hdr, sizeof(hdr), "STETOSKOP OSKÜLTASYON · Üfürüm Şiddeti: %%%d · Skor: %d/%d", sig_pct, s.score, s.total);
        }
        const char* sub = s.answered ? sc.clue : s.feedback.c_str();
        render_phono_top(ctx, sc.murmur, hdr, sub, s.proximity, t);
    }
}

void update_practice_tab(UiContext& ctx) {
    const InputState& in = ctx.input;

    if (ctx.hands_on == HandsOnMode::Electrode) {
        auto& e = ctx.elec_sim;
        int total = e.special_set ? 4 : 10;
        if (in.down & KEY_B) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_X) { e.show_hints = !e.show_hints; audio::play_tick(ctx.config.sound_enabled); return; }

        if (e.finished) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty > 160)) {
                init_electrode(ctx, !e.special_set);
                audio::play_confirm(ctx.config.sound_enabled);
            }
            return;
        }

        if (std::abs(in.cpad_dx) > 0.05f) e.cur_x = std::clamp(e.cur_x + static_cast<int>(in.cpad_dx * 3.5f), 20, 152);
        if (std::abs(in.cpad_dy) > 0.05f) e.cur_y = std::clamp(e.cur_y - static_cast<int>(in.cpad_dy * 3.5f), 56, 200);
        if (in.repeat & KEY_DLEFT)  e.cur_x = std::max(20,  e.cur_x - 4);
        if (in.repeat & KEY_DRIGHT) e.cur_x = std::min(152, e.cur_x + 4);
        if (in.repeat & KEY_DUP)    e.cur_y = std::max(56,  e.cur_y - 4);
        if (in.repeat & KEY_DDOWN)  e.cur_y = std::min(200, e.cur_y + 4);

        bool place_now = (in.down & KEY_A) != 0;
        if (in.touch_up) {
            if (Rect{176, 30, 136, 22}.contains(in.last_tx, in.last_ty)) {
                init_electrode(ctx, !e.special_set); audio::play_tick(ctx.config.sound_enabled); return;
            }
            if (Rect{176, 150, 136, 24}.contains(in.last_tx, in.last_ty)) {
                e.show_hints = !e.show_hints; audio::play_tick(ctx.config.sound_enabled); return;
            }
            if (Rect{176, 180, 136, 24}.contains(in.last_tx, in.last_ty)) {
                ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return;
            }
            if (Rect{12, 52, 152, 154}.contains(in.last_tx, in.last_ty)) {
                e.cur_x = in.last_tx; e.cur_y = in.last_ty; place_now = true;
            }
        }
        if (place_now) {
            const ProbeTarget& tgt = e.special_set ? kSpecProbes[e.step] : kStdProbes[e.step];
            ++e.attempts;
            double dist = std::hypot(static_cast<double>(e.cur_x - tgt.tx), static_cast<double>(e.cur_y - tgt.ty));
            if (dist <= 20.0) {
                e.placed_x[e.step] = tgt.tx; e.placed_y[e.step] = tgt.ty; e.placed_ok[e.step] = true;
                ++e.correct; e.last_wrong = false;
                e.feedback = std::string("✓ ") + tgt.name + " tam doğru noktada!";
                audio::play_confirm(ctx.config.sound_enabled);
                ++e.step;
                if (e.step >= total) e.finished = true;
            } else {
                e.last_wrong = true; e.feedback = tgt.error_tip;
                audio::play_error(ctx.config.sound_enabled);
            }
        }
        return;
    }

    if (ctx.hands_on == HandsOnMode::CodeBlue) {
        auto& c = ctx.code_sim;
        const auto& sc = kCodeScenarios[c.scenario_idx % 6];
        if (c.shock_flash > 0) --c.shock_flash;
        if (c.charge_frames > 0) {
            --c.charge_frames;
            if (c.charge_frames == 0) {
                c.charged = true;
                c.feedback = "200 J ŞARJ HAZIR! Şok vermek için [ŞOKLA] veya L+R bas!";
            }
        }
        if (in.down & KEY_B) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }

        if (c.resolved) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 150 && in.last_ty < 210)) {
                init_code_blue(ctx, (c.scenario_idx + 1) % 6);
                audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }

        auto deliver_shock = [&]() {
            if (!c.charged) { c.feedback = "Önce [ŞARJ ET] ile 200 J kondansatörü doldur!"; audio::play_error(ctx.config.sound_enabled); return; }
            c.charged = false; c.shock_flash = 10;
            audio::play_defib_shock(ctx.config.sound_enabled);
            if (sc.correct_action == 0 && !c.sync_on)      { c.resolved = true; c.success = true; c.feedback = sc.win_msg; }
            else if (sc.correct_action == 1 && c.sync_on)  { c.resolved = true; c.success = true; c.feedback = sc.win_msg; }
            else if (sc.correct_action == 1 && !c.sync_on) { c.feedback = "HATA! Nabızlı SVT'de SYNC açmadan şok verdin (R-on-T/VF riski)! SYNC aç!"; }
            else if (sc.correct_action == 3)               { c.feedback = "HATA! ASİSTOLİ ŞOKLANMAZ! Kesintisiz KPR + IV Adrenalin uygula!"; }
            else if (sc.correct_action == 4)               { c.feedback = "HATA! Konuşan hastayı şokladın! Önce Nabız & Kablo kontrol et!"; }
            else                                           { c.feedback = "HATA! Tam AV blokta şok değil Transkutanöz Pacing gerekir!"; }
        };

        if (c.charged && (in.held & KEY_L) && (in.held & KEY_R) && ((in.down & KEY_L) || (in.down & KEY_R))) {
            deliver_shock();
            return;
        }

        if (in.repeat & KEY_DLEFT)  { c.cursor = (c.cursor + 5) % 6; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DRIGHT) { c.cursor = (c.cursor + 1) % 6; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DUP)    { c.cursor = (c.cursor + 4) % 6; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DDOWN)  { c.cursor = (c.cursor + 2) % 6; audio::play_tick(ctx.config.sound_enabled); }

        int act = (in.down & KEY_A) ? c.cursor : -1;
        if (in.touch_up) {
            if (Rect{8, 30, 64, 20}.contains(in.last_tx, in.last_ty))   { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{220, 30, 92, 20}.contains(in.last_tx, in.last_ty)) { init_code_blue(ctx, (c.scenario_idx + 1) % 6); audio::play_tick(ctx.config.sound_enabled); return; }
            for (int i = 0; i < 6; ++i) {
                int bx = 10 + (i % 2) * 154, by = 56 + (i / 2) * 44;
                if (Rect{bx, by, 146, 38}.contains(in.last_tx, in.last_ty)) { c.cursor = i; act = i; break; }
            }
        }
        if (act >= 0) {
            if (act == 0) {
                c.pulse_checked = true; c.feedback = sc.pulse_msg;
                if (sc.correct_action == 4) { c.resolved = true; c.success = true; c.feedback = sc.win_msg; audio::play_confirm(ctx.config.sound_enabled); }
                else audio::play_tick(ctx.config.sound_enabled);
            } else if (act == 1) {
                c.sync_on = !c.sync_on;
                c.feedback = c.sync_on ? "SYNC AÇILDI: Senkronize kardiyoversiyona hazır." : "SYNC KAPATILDI: Defibrilasyon (asenkron) modu.";
                audio::play_tick(ctx.config.sound_enabled);
            } else if (act == 2) {
                c.charge_frames = 28; c.feedback = "200 J kondansatör şarj oluyor...";
                audio::play_defib_charge(ctx.config.sound_enabled);
            } else if (act == 3) {
                deliver_shock();
            } else if (act == 4) {
                if (sc.correct_action == 3) { c.resolved = true; c.success = true; c.feedback = sc.win_msg; audio::play_confirm(ctx.config.sound_enabled); }
                else { c.feedback = "KPR başlatıldı — ama bu ritimde asıl kesin müdahaleyi (Şok/Pacing/Kablo) uygula!"; audio::play_error(ctx.config.sound_enabled); }
            } else if (act == 5) {
                c.pacing_on = true;
                if (sc.correct_action == 2) { c.resolved = true; c.success = true; c.feedback = sc.win_msg; audio::play_confirm(ctx.config.sound_enabled); }
                else { c.pacing_on = false; c.feedback = "Bu ritimde Pacing endike değil! Ritim ve nabza göre karar ver."; audio::play_error(ctx.config.sound_enabled); }
            }
        }
        return;
    }

    if (ctx.hands_on == HandsOnMode::Stethoscope) {
        auto& s = ctx.stetho_sim;
        const auto& sc = kStethoCases[s.case_idx % 6];
        if (in.down & KEY_B) {
            if (s.choosing_dx && !s.answered) { s.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
            ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return;
        }

        if (s.answered) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 164 && in.last_ty < 210)) {
                init_stetho(ctx, (s.case_idx + 1) % 6); audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }

        if (s.choosing_dx) {
            if (in.repeat & KEY_DDOWN) { s.dx_cursor = (s.dx_cursor + 1) % 6; audio::play_tick(ctx.config.sound_enabled); }
            if (in.repeat & KEY_DUP)   { s.dx_cursor = (s.dx_cursor + 5) % 6; audio::play_tick(ctx.config.sound_enabled); }
            int pick = (in.down & KEY_A) ? s.dx_cursor : -1;
            if (in.touch_up) {
                if (Rect{8, 30, 66, 20}.contains(in.last_tx, in.last_ty)) { s.choosing_dx = false; audio::play_tick(ctx.config.sound_enabled); return; }
                for (int i = 0; i < 6; ++i) {
                    if (Rect{10 + (i % 2) * 154, 58 + (i / 2) * 44, 146, 38}.contains(in.last_tx, in.last_ty)) { pick = i; break; }
                }
            }
            if (pick >= 0) {
                s.answered = true; ++s.total;
                s.correct = (pick == (s.case_idx % 6));
                if (s.correct) { ++s.score; audio::play_confirm(ctx.config.sound_enabled); }
                else audio::play_error(ctx.config.sound_enabled);
            }
            return;
        }

        if (std::abs(in.cpad_dx) > 0.05f) s.cur_x = std::clamp(s.cur_x + static_cast<int>(in.cpad_dx * 3.5f), 26, 148);
        if (std::abs(in.cpad_dy) > 0.05f) s.cur_y = std::clamp(s.cur_y - static_cast<int>(in.cpad_dy * 3.5f), 64, 184);
        if (in.repeat & KEY_DLEFT)  s.cur_x = std::max(26,  s.cur_x - 5);
        if (in.repeat & KEY_DRIGHT) s.cur_x = std::min(148, s.cur_x + 5);
        if (in.repeat & KEY_DUP)    s.cur_y = std::max(64,  s.cur_y - 5);
        if (in.repeat & KEY_DDOWN)  s.cur_y = std::min(184, s.cur_y + 5);
        if (in.touch_held && Rect{16, 54, 144, 148}.contains(in.touch_x, in.touch_y)) {
            s.cur_x = std::clamp(in.touch_x, 26, 148);
            s.cur_y = std::clamp(in.touch_y, 64, 184);
        }

        double d = std::hypot(static_cast<double>(s.cur_x - sc.fx), static_cast<double>(s.cur_y - sc.fy));
        s.proximity = static_cast<float>(std::clamp(1.0 - d / 78.0, 0.12, 1.0));

        if (in.down & KEY_A) { s.choosing_dx = true; s.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.touch_up) {
            if (Rect{176, 142, 136, 30}.contains(in.last_tx, in.last_ty)) { s.choosing_dx = true; s.dx_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{176, 178, 136, 24}.contains(in.last_tx, in.last_ty)) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
        }
        return;
    }

    if (ctx.hands_on == HandsOnMode::Stabilize) {
        auto& st = ctx.stab_sim;
        const auto& sc = kStabCases[st.case_idx % 5];
        if (in.down & KEY_B) { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }

        if (st.finished) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 156 && in.last_ty < 210)) {
                init_stabilize(ctx, (st.case_idx + 1) % 5); audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }

        if (in.repeat & KEY_DLEFT)  { st.cursor = (st.cursor + 5) % 6; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DRIGHT) { st.cursor = (st.cursor + 1) % 6; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DUP)    { st.cursor = (st.cursor + 4) % 6; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DDOWN)  { st.cursor = (st.cursor + 2) % 6; audio::play_tick(ctx.config.sound_enabled); }

        int act = (in.down & KEY_A) ? st.cursor : -1;
        if (in.touch_up) {
            if (Rect{8, 30, 64, 20}.contains(in.last_tx, in.last_ty))   { ctx.hands_on = HandsOnMode::None; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{220, 30, 92, 20}.contains(in.last_tx, in.last_ty)) { init_stabilize(ctx, (st.case_idx + 1) % 5); audio::play_tick(ctx.config.sound_enabled); return; }
            for (int i = 0; i < 6; ++i) {
                int bx = 10 + (i % 2) * 154, by = 58 + (i / 2) * 44;
                if (Rect{bx, by, 146, 38}.contains(in.last_tx, in.last_ty)) { st.cursor = i; act = i; break; }
            }
        }
        if (act >= 0) {
            --st.moves_left;
            if (act == 0) {
                st.hemo.preload_pct = std::clamp(st.hemo.preload_pct + 32, 40, 160);
                if (sc.preset == HemoPreset::CardiogenicShock) {
                    st.hemo.contract_pct = std::max(30, st.hemo.contract_pct - 10);
                    st.feedback = "UYARI! Kardiyojenik şokta aşırı sıvı akciğer ödemini artırdı!";
                } else st.feedback = "IV Sıvı Bolusu uygulandı (Önyük↑, SV↑).";
            } else if (act == 1) {
                st.hemo.svr_pct = std::clamp(st.hemo.svr_pct + 52, 35, 200);
                st.hemo.contract_pct = std::clamp(st.hemo.contract_pct + 10, 35, 160);
                st.feedback = "Noradrenalin başlandı (SVR↑↑, MAP↑↑).";
            } else if (act == 2) {
                st.hemo.contract_pct = std::clamp(st.hemo.contract_pct + 48, 35, 160);
                st.hemo.svr_pct = std::max(35, st.hemo.svr_pct - 12);
                st.feedback = "Dobutamin başlandı (Kontraktilite↑↑, CO↑↑).";
            } else if (act == 3) {
                st.hemo.preload_pct = std::max(30, st.hemo.preload_pct - 34);
                st.hemo.svr_pct = std::max(35, st.hemo.svr_pct - 24);
                st.feedback = (sc.preset == HemoPreset::RvInfarct || sc.preset == HemoPreset::HypovolemicShock)
                    ? "KRİTİK HATA! RV MI/Hipovolemide Nitrat önyükü çökertti!" : "IV Nitrat verildi (Önyük↓, Ardyük↓).";
            } else if (act == 4) {
                st.hemo.hr_bpm = std::max(44, st.hemo.hr_bpm - 22);
                st.hemo.contract_pct = std::max(30, st.hemo.contract_pct - 16);
                st.feedback = (sc.preset == HemoPreset::CardiogenicShock)
                    ? "KRİTİK HATA! Kardiyojenik şokta Beta-Bloker debiyi çökertti!" : "IV Beta-Bloker verildi (HR↓, O2 tüketimi↓).";
            } else if (act == 5) {
                st.hemo.svr_pct = std::max(45, st.hemo.svr_pct - 34);
                st.hemo.preload_pct = std::max(40, st.hemo.preload_pct - 18);
                st.feedback = "Vazodilatatör/Diüretik verildi (SVR↓, Önyük↓).";
            }

            HemoMetrics hm = engine::compute_hemodynamics(st.hemo);
            bool in_target = (hm.map >= sc.min_map && hm.map <= sc.max_map && hm.sbp <= sc.max_sbp);
            if (sc.preset == HemoPreset::CardiogenicShock && hm.co_lpm < 3.8f) in_target = false;

            if (in_target) {
                st.finished = true; st.won = true;
                st.feedback = "✓ HASTA STABİLİZE EDİLDİ! MAP ve debi hedef yeşil bantta!";
                audio::play_confirm(ctx.config.sound_enabled);
            } else if (st.moves_left <= 0) {
                st.finished = true; st.won = false;
                st.feedback = "Hamle bitti — hedef MAP'e ulaşılamadı! Tekrar dene (A).";
                audio::play_error(ctx.config.sound_enabled);
            } else {
                audio::play_tick(ctx.config.sound_enabled);
            }
        }
        return;
    }

    if (ctx.quiz.active) {
        if (ctx.quiz.finished) {
            if (in.down & KEY_B) { ctx.quiz.active = false; audio::play_tick(ctx.config.sound_enabled); return; }
            if (in.down & KEY_A) {
                uint32_t seed = static_cast<uint32_t>(std::time(nullptr)) ^ (ctx.frame_tick * 2654435761u);
                ctx.quiz.start(ctx.quiz.mode, ctx.quiz.scope, seed, ctx.stats);
                audio::play_confirm(ctx.config.sound_enabled);
                return;
            }
            if (in.touch_up) {
                if (Rect{16, 164, 138, 34}.contains(in.last_tx, in.last_ty)) {
                    uint32_t seed = static_cast<uint32_t>(std::time(nullptr)) ^ (ctx.frame_tick * 2654435761u);
                    ctx.quiz.start(ctx.quiz.mode, ctx.quiz.scope, seed, ctx.stats);
                    audio::play_confirm(ctx.config.sound_enabled);
                } else if (Rect{166, 164, 138, 34}.contains(in.last_tx, in.last_ty)) {
                    ctx.quiz.active = false;
                    audio::play_tick(ctx.config.sound_enabled);
                }
            }
            return;
        }

        if (in.down & KEY_B) { ctx.quiz.active = false; persist_if_dirty(ctx); audio::play_tick(ctx.config.sound_enabled); return; }
        if (in.down & KEY_X) { ctx.lib_12lead = !ctx.lib_12lead; audio::play_tick(ctx.config.sound_enabled); }

        if (ctx.quiz.answered) {
            if ((in.down & KEY_A) || (in.touch_up && in.last_ty >= 54 && in.last_ty < 210)) {
                ctx.quiz.advance(ctx.stats);
                ctx.frozen = false;
                audio::play_tick(ctx.config.sound_enabled);
            }
            return;
        }

        if (in.repeat & KEY_DDOWN) { ctx.quiz_cursor = (ctx.quiz_cursor + 1) % 4; audio::play_tick(ctx.config.sound_enabled); }
        if (in.repeat & KEY_DUP)   { ctx.quiz_cursor = (ctx.quiz_cursor + 3) % 4; audio::play_tick(ctx.config.sound_enabled); }

        int pick = (in.down & KEY_A) ? ctx.quiz_cursor : -1;
        if (in.touch_up) {
            if (Rect{8,   30, 68, 20}.contains(in.last_tx, in.last_ty)) { ctx.frozen = !ctx.frozen; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{80,  30, 76, 20}.contains(in.last_tx, in.last_ty)) { ctx.lib_12lead = !ctx.lib_12lead; audio::play_tick(ctx.config.sound_enabled); return; }
            if (Rect{160, 30, 74, 20}.contains(in.last_tx, in.last_ty)) { audio::play_tick(ctx.config.sound_enabled); open_caliper(ctx); return; }
            if (Rect{238, 30, 74, 20}.contains(in.last_tx, in.last_ty)) { ctx.quiz.active = false; persist_if_dirty(ctx); audio::play_tick(ctx.config.sound_enabled); return; }
            for (int i = 0; i < 4; ++i) {
                if (Rect{8, 55 + i * 33, 304, 30}.contains(in.last_tx, in.last_ty)) { pick = i; break; }
            }
        }
        if (pick >= 0) {
            bool ok = ctx.quiz.submit(pick, ctx.stats);
            ctx.dirty_save = true;
            persist_if_dirty(ctx);
            if (ok) audio::play_confirm(ctx.config.sound_enabled);
            else    audio::play_error(ctx.config.sound_enabled);
        }
        return;
    }

    if (in.down & (KEY_DLEFT | KEY_DRIGHT)) {
        ctx.practice_sub = (ctx.practice_sub == PracticeSub::Tests) ? PracticeSub::HandsOn : PracticeSub::Tests;
        ctx.quiz_cursor = 0;
        audio::play_tick(ctx.config.sound_enabled);
        return;
    }
    if ((in.down & KEY_X) && ctx.practice_sub == PracticeSub::Tests) {
        ctx.quiz_scope = static_cast<QuizScope>((static_cast<int>(ctx.quiz_scope) + 1) % 4);
        audio::play_tick(ctx.config.sound_enabled);
        return;
    }
    if (in.repeat & KEY_DDOWN) { ctx.quiz_cursor = (ctx.quiz_cursor + 1) % 4; audio::play_tick(ctx.config.sound_enabled); }
    if (in.repeat & KEY_DUP)   { ctx.quiz_cursor = (ctx.quiz_cursor + 3) % 4; audio::play_tick(ctx.config.sound_enabled); }

    int launch = (in.down & KEY_A) ? ctx.quiz_cursor : -1;
    if (in.touch_up) {
        if (Rect{8,   30, 148, 20}.contains(in.last_tx, in.last_ty)) { ctx.practice_sub = PracticeSub::Tests;   ctx.quiz_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (Rect{164, 30, 148, 20}.contains(in.last_tx, in.last_ty)) { ctx.practice_sub = PracticeSub::HandsOn; ctx.quiz_cursor = 0; audio::play_tick(ctx.config.sound_enabled); return; }
        if (ctx.practice_sub == PracticeSub::Tests && Rect{8, 54, 304, 18}.contains(in.last_tx, in.last_ty)) {
            int s = (in.last_tx - 8) / 76;
            if (s >= 0 && s < 4) { ctx.quiz_scope = static_cast<QuizScope>(s); audio::play_tick(ctx.config.sound_enabled); return; }
        }
        int start_y = (ctx.practice_sub == PracticeSub::Tests) ? 76 : 56;
        int step_y  = (ctx.practice_sub == PracticeSub::Tests) ? 32 : 36;
        int card_h  = (ctx.practice_sub == PracticeSub::Tests) ? 29 : 33;
        for (int i = 0; i < 4; ++i) {
            if (Rect{8, start_y + i * step_y, 304, card_h}.contains(in.last_tx, in.last_ty)) { launch = i; break; }
        }
    }

    if (launch >= 0) {
        if (ctx.practice_sub == PracticeSub::Tests) {
            ctx.quiz_cursor = 0;
            ctx.frozen = false;
            ctx.lib_12lead = (ctx.quiz_scope == QuizScope::Lead12);
            uint32_t seed = static_cast<uint32_t>(std::time(nullptr)) ^ (ctx.frame_tick * 2654435761u);
            ctx.quiz.start(static_cast<QuizMode>(launch), ctx.quiz_scope, seed, ctx.stats);
            audio::play_confirm(ctx.config.sound_enabled);
        } else {
            launch_hands_on(ctx, static_cast<HandsOnMode>(launch + 1));
            audio::play_confirm(ctx.config.sound_enabled);
        }
    }
}

void render_practice_tab(const UiContext& ctx, const ThemeTokens& t) {
    Color ink = theme::ink_on_accent(t.mode);

    if (ctx.hands_on == HandsOnMode::Electrode) {
        const auto& e = ctx.elec_sim;
        int total = e.special_set ? 4 : 10;
        bool back_v = e.special_set && (e.step >= 1);

        draw_torso_diagram(16, 52, back_v, e.show_hints, t);

        for (int i = 0; i < e.step && i < total; ++i) {
            const ProbeTarget& pt = e.special_set ? kSpecProbes[i] : kStdProbes[i];
            if (e.special_set && ((back_v && i == 0) || (!back_v && i >= 1))) continue;
            ui::fill_circle(pt.tx, pt.ty, 5, pt.clr);
            ui::fill_circle(pt.tx, pt.ty, 2, Color::hex(0xFFFFFF));
        }

        if (!e.finished && e.show_hints) {
            const ProbeTarget& cur_t = e.special_set ? kSpecProbes[e.step] : kStdProbes[e.step];
            ui::fill_circle(cur_t.tx, cur_t.ty, 8, blend_color(t.bg, t.ok, 90));
            ui::fill_circle(cur_t.tx, cur_t.ty, 5, t.bg);
        }
        if (!e.finished) {
            ui::hline(e.cur_x - 6, e.cur_y, 13, t.warn);
            ui::vline(e.cur_x, e.cur_y - 6, 13, t.warn);
        }

        ui::draw_card(176, 30, 136, 22, t.accent, t.accent_subtle, t.bg);
        font::draw_line(e.special_set ? "Mod: Özel (V4R/V7-9)" : "Mod: Standart (10)", 244.0f, 35.0f, 0.48f, true, t.accent, font::Align::Center, 130.0f);

        ui::draw_card(176, 58, 136, 86, t.border, t.surface, t.bg);
        char pbuf[32];
        std::snprintf(pbuf, sizeof(pbuf), "İlerleme: %d / %d", e.step, total);
        font::draw_line(pbuf, 244.0f, 66.0f, 0.56f, true, t.text_primary, font::Align::Center, 126.0f);
        if (!e.finished) {
            const ProbeTarget& cur_t = e.special_set ? kSpecProbes[e.step] : kStdProbes[e.step];
            ui::fill_circle(244, 96, 10, cur_t.clr);
            font::draw_line(cur_t.name,      244.0f, 112.0f, 0.52f, true, t.accent, font::Align::Center, 126.0f);
            font::draw_line(cur_t.iec_color, 244.0f, 126.0f, 0.46f, false, t.text_muted, font::Align::Center, 126.0f);
        } else {
            font::draw_line("TAMAMLANDI!", 244.0f, 96.0f, 0.62f, true, t.ok, font::Align::Center, 126.0f);
            font::draw_line("A: Diğer Set", 244.0f, 118.0f, 0.50f, false, t.text_secondary, font::Align::Center, 126.0f);
        }

        ui::draw_card(176, 150, 136, 24, t.border, t.surface, t.bg);
        font::draw_line(e.show_hints ? "Kılavuz: Açık (X)" : "Kılavuz: Kapalı (X)", 244.0f, 156.0f, 0.48f, true, t.text_secondary, font::Align::Center, 128.0f);
        ui::draw_card(176, 180, 136, 24, t.border, t.surface, t.bg);
        font::draw_line("← Menüye Dön (B)", 244.0f, 186.0f, 0.50f, false, t.text_secondary, font::Align::Center, 128.0f);
        return;
    }

    if (ctx.hands_on == HandsOnMode::CodeBlue) {
        const auto& c = ctx.code_sim;
        ui::draw_card(8,   30, 64, 20, t.border, t.surface, t.bg);
        font::draw_line("← Menü", 40.0f, 34.0f, 0.50f, true, t.text_primary, font::Align::Center, 60.0f);
        char vh[32];
        std::snprintf(vh, sizeof(vh), "Vaka %d/6", (c.scenario_idx % 6) + 1);
        font::draw_line(vh, 146.0f, 34.0f, 0.56f, true, t.danger, font::Align::Center, 120.0f);
        ui::draw_card(220, 30, 92, 20, t.accent, t.accent_subtle, t.bg);
        font::draw_line("Sonraki Vaka →", 266.0f, 34.0f, 0.48f, true, t.accent, font::Align::Center, 86.0f);

        struct Btn { const char* lbl; const char* sub; Color clr; };
        Btn btns[6] = {
            {"1. Nabız / Kablo",   c.pulse_checked ? "Kontrol Edildi" : "Önce Bak!", t.accent},
            {"2. SYNC Modu",       c.sync_on ? "SYNC: AÇIK" : "SYNC: KAPALI",        t.warn},
            {"3. ŞARJ ET (200J)",  c.charged ? "DOLU!" : "Kondansatör",              t.warn},
            {"4. ŞOKLA (L+R)",     c.charged ? "HAZIR! BAS!" : "Önce Şarj Et",       t.danger},
            {"5. KPR + Adrenalin", "Şoklanamaz Ritim",                               t.ok},
            {"6. Pacing (70/dk)",  "Transkutanöz Pil",                               t.ecg_caliper}
        };

        for (int i = 0; i < 6; ++i) {
            int bx = 10 + (i % 2) * 154, by = 56 + (i / 2) * 44;
            bool sel = (c.cursor == i);
            bool hot = (i == 3 && c.charged);
            Color fill = hot ? t.danger : (sel ? t.surface_alt : t.surface);
            Color bdr  = hot ? t.warn : (sel ? btns[i].clr : t.border);
            ui::draw_card(bx, by, 146, 38, bdr, fill, t.bg);
            ui::fill_rect(bx + 1, by + 4, 3, 30, btns[i].clr);
            font::draw_line(btns[i].lbl, static_cast<float>(bx + 10), static_cast<float>(by + 5),  0.56f, true, hot ? Color::hex(0xFFFFFF) : t.text_primary, font::Align::Left, 132.0f);
            font::draw_line(btns[i].sub, static_cast<float>(bx + 10), static_cast<float>(by + 21), 0.46f, hot,  hot ? Color::hex(0xFFFFFF) : t.text_muted, font::Align::Left, 132.0f);
        }

        if (c.resolved) {
            ui::draw_card(44, 188, 232, 20, t.ok, t.ok, t.bg);
            font::draw_line("Sonraki Mavi Kod Vakası → (A)", 160.0f, 191.0f, 0.54f, true, ink, font::Align::Center, 224.0f);
        } else {
            font::draw_line("D-Pad+A veya Dokun · Şarjlıyken L+R ile şokla!", 160.0f, 194.0f, 0.48f, false, t.text_muted, font::Align::Center, 306.0f);
        }
        return;
    }

    if (ctx.hands_on == HandsOnMode::Stethoscope) {
        const auto& s = ctx.stetho_sim;
        if (s.choosing_dx || s.answered) {
            ui::draw_card(8, 30, 66, 20, t.border, t.surface, t.bg);
            font::draw_line("← Dinle", 41.0f, 34.0f, 0.50f, true, t.text_primary, font::Align::Center, 60.0f);
            font::draw_line("Üfürüm Tanısını Seç:", 196.0f, 34.0f, 0.58f, true, t.accent, font::Align::Center, 210.0f);

            for (int i = 0; i < 6; ++i) {
                int bx = 10 + (i % 2) * 154, by = 58 + (i / 2) * 44;
                Color bdr = t.border, fl = t.surface, txt = t.text_primary;
                if (s.answered) {
                    if (i == (s.case_idx % 6)) { bdr = t.ok; fl = blend_color(t.surface, t.ok, 55); txt = t.ok; }
                } else if (s.dx_cursor == i) { bdr = t.accent; fl = t.surface_alt; }
                ui::draw_card(bx, by, 146, 38, bdr, fl, t.bg);
                font::draw_line(kStethoCases[i].name,       static_cast<float>(bx + 8), static_cast<float>(by + 6),  0.54f, true, txt, font::Align::Left, 132.0f);
                font::draw_line(kStethoCases[i].focus_name, static_cast<float>(bx + 8), static_cast<float>(by + 22), 0.44f, false, t.text_muted, font::Align::Left, 132.0f);
            }
            if (s.answered) {
                ui::draw_card(48, 188, 224, 20, t.accent, t.accent, t.bg);
                font::draw_line("Sonraki Hasta → (A / Dokun)", 160.0f, 191.0f, 0.54f, true, ink, font::Align::Center, 214.0f);
            }
            return;
        }

        draw_torso_diagram(16, 52, false, true, t);
        static constexpr int kFx[4] = {74, 98, 96, 112};
        static constexpr int kFy[4] = {90, 90, 122, 130};
        static constexpr const char* kFl[4] = {"A", "P", "T", "M"};
        for (int i = 0; i < 4; ++i) {
            ui::fill_circle(kFx[i], kFy[i], 6, t.surface_alt);
            font::draw_line(kFl[i], static_cast<float>(kFx[i]), static_cast<float>(kFy[i] - 5), 0.44f, true, t.accent, font::Align::Center, 12.0f);
        }
        ui::fill_circle(s.cur_x, s.cur_y, 9, t.ecg_caliper);
        ui::fill_circle(s.cur_x, s.cur_y, 6, t.surface);
        ui::fill_circle(s.cur_x, s.cur_y, 3, t.danger);

        ui::draw_card(176, 32, 136, 102, t.border, t.surface, t.bg);
        font::draw_line("Oskültasyon Odakları", 244.0f, 38.0f, 0.52f, true, t.accent, font::Align::Center, 128.0f);
        font::draw_line("A: Aort · P: Pulmoner", 244.0f, 56.0f, 0.46f, false, t.text_secondary, font::Align::Center, 128.0f);
        font::draw_line("T: Trik. · M: Mitral", 244.0f, 70.0f, 0.46f, false, t.text_secondary, font::Align::Center, 128.0f);

        int bar_w = static_cast<int>(116.0f * s.proximity);
        ui::draw_card(186, 94, 116, 14, t.border, t.bg, t.surface);
        ui::fill_rect(188, 96, std::max(4, bar_w - 4), 10, s.proximity > 0.72f ? t.ok : t.warn);
        font::draw_line("Üfürüm Netliği (Sesi Dinle)", 244.0f, 112.0f, 0.44f, false, t.text_muted, font::Align::Center, 128.0f);

        ui::draw_card(176, 142, 136, 30, t.accent, t.accent, t.bg);
        font::draw_line("Tanı Seç (A)", 244.0f, 150.0f, 0.62f, true, ink, font::Align::Center, 128.0f);
        ui::draw_card(176, 178, 136, 24, t.border, t.surface, t.bg);
        font::draw_line("← Menü (B)", 244.0f, 184.0f, 0.50f, false, t.text_secondary, font::Align::Center, 128.0f);
        return;
    }

    if (ctx.hands_on == HandsOnMode::Stabilize) {
        const auto& st = ctx.stab_sim;
        const auto& sc = kStabCases[st.case_idx % 5];
        ui::draw_card(8,   30, 64, 20, t.border, t.surface, t.bg);
        font::draw_line("← Menü", 40.0f, 34.0f, 0.50f, true, t.text_primary, font::Align::Center, 60.0f);
        font::draw_line(sc.name, 146.0f, 34.0f, 0.54f, true, t.warn, font::Align::Center, 144.0f);
        ui::draw_card(220, 30, 92, 20, t.accent, t.accent_subtle, t.bg);
        font::draw_line("Sonraki Vaka →", 266.0f, 34.0f, 0.48f, true, t.accent, font::Align::Center, 86.0f);

        struct Interv { const char* lbl; const char* eff; Color clr; };
        Interv ivs[6] = {
            {"1. IV Sıvı Bolusu", "Önyük↑ · SV↑",         t.ecg_caliper},
            {"2. Noradrenalin",   "SVR↑↑ · MAP↑↑",        t.ok},
            {"3. Dobutamin",      "Kontraktilite↑↑ CO↑",  t.accent},
            {"4. Nitrat (NTG)",   "Önyük↓↓ · Koroner↑",   t.warn},
            {"5. Beta-Bloker",    "HR↓ · Kontraktilite↓", t.warn},
            {"6. ACEi / Diüret.", "SVR↓ · Volüm↓",        t.danger}
        };
        for (int i = 0; i < 6; ++i) {
            int bx = 10 + (i % 2) * 154, by = 58 + (i / 2) * 44;
            bool sel = (st.cursor == i);
            ui::draw_card(bx, by, 146, 38, sel ? ivs[i].clr : t.border, sel ? t.surface_alt : t.surface, t.bg);
            ui::fill_rect(bx + 1, by + 4, 3, 30, ivs[i].clr);
            font::draw_line(ivs[i].lbl, static_cast<float>(bx + 10), static_cast<float>(by + 5),  0.56f, true, t.text_primary, font::Align::Left, 132.0f);
            font::draw_line(ivs[i].eff, static_cast<float>(bx + 10), static_cast<float>(by + 21), 0.46f, false, t.text_muted, font::Align::Left, 132.0f);
        }
        if (st.finished) {
            ui::draw_card(44, 188, 232, 20, st.won ? t.ok : t.danger, st.won ? t.ok : t.danger, t.bg);
            font::draw_line(st.won ? "✓ Sonraki Hasta → (A)" : "✕ Tekrar / Sonraki → (A)", 160.0f, 191.0f, 0.54f, true, Color::hex(0xFFFFFF), font::Align::Center, 224.0f);
        } else {
            font::draw_line("En fazla 3 hamlede hastayı hedef MAP/CO bandına sok!", 160.0f, 194.0f, 0.48f, false, t.text_muted, font::Align::Center, 306.0f);
        }
        return;
    }

    if (ctx.quiz.active) {
        if (ctx.quiz.finished) {
            ui::draw_card(16, 42, 288, 108, t.accent, t.surface, t.bg);
            font::draw_line("Test Tamamlandı!", 160.0f, 56.0f, 0.84f, true, t.accent, font::Align::Center, 260.0f);
            char s1[64], s2[64];
            std::snprintf(s1, sizeof(s1), "Skor: %u puan", static_cast<unsigned>(ctx.quiz.score));
            std::snprintf(s2, sizeof(s2), "Doğru: %u / %d  ·  En İyi Seri: %u",
                          static_cast<unsigned>(ctx.quiz.correct_count), ctx.quiz.question_num, static_cast<unsigned>(ctx.stats.best_streak));
            font::draw_line(s1, 160.0f, 88.0f, 0.72f, true, t.text_primary, font::Align::Center, 260.0f);
            font::draw_line(s2, 160.0f, 114.0f, 0.58f, false, t.text_secondary, font::Align::Center, 260.0f);

            ui::draw_card(16,  164, 138, 34, t.accent, t.accent, t.bg);
            font::draw_line("Tekrar (A)", 85.0f, 174.0f, 0.64f, true, ink, font::Align::Center, 130.0f);
            ui::draw_card(166, 164, 138, 34, t.border, t.surface, t.bg);
            font::draw_line("Menü (B)", 235.0f, 174.0f, 0.64f, false, t.text_secondary, font::Align::Center, 130.0f);
            return;
        }

        ui::draw_card(8,   30, 68, 20, ctx.frozen ? t.warn : t.border, ctx.frozen ? t.surface_alt : t.surface, t.bg);
        font::draw_line(ctx.frozen ? "Oynat" : "Dondur", 42.0f, 34.0f, 0.52f, ctx.frozen, ctx.frozen ? t.warn : t.text_primary, font::Align::Center, 64.0f);

        bool is12 = ctx.current_use_12lead();
        ui::draw_card(80,  30, 76, 20, is12 ? t.accent : t.border, is12 ? t.accent_subtle : t.surface, t.bg);
        font::draw_line(is12 ? "Tek Şerit" : "12-Deriv.", 118.0f, 34.0f, 0.52f, true, is12 ? t.accent : t.text_primary, font::Align::Center, 72.0f);

        ui::draw_card(160, 30, 74, 20, t.border, t.surface, t.bg);
        font::draw_line("2D Pergel", 197.0f, 34.0f, 0.52f, true, t.ecg_caliper, font::Align::Center, 70.0f);

        ui::draw_card(238, 30, 74, 20, t.border, t.surface, t.bg);
        font::draw_line("Bitir (B)", 275.0f, 34.0f, 0.52f, false, t.text_secondary, font::Align::Center, 70.0f);

        static constexpr const char* kLet[4] = {"A", "B", "C", "D"};
        const QuizBankItem* bi = ctx.quiz.current_bank_item();
        for (int i = 0; i < 4; ++i) {
            int y = 55 + i * 33;
            const char* label_txt = "";
            if (bi) {
                label_txt = bi->options[ctx.quiz.current.bank_opt_map[static_cast<size_t>(i)]];
            } else if (const EcgPattern* opt = find_pattern_by_id(ctx.quiz.current.option_ids[static_cast<size_t>(i)])) {
                label_txt = opt->name_tr;
            }
            Color bdr = t.border, fl = t.surface, txt = t.text_primary;
            if (ctx.quiz.answered) {
                if (i == ctx.quiz.current.correct_slot) { bdr = t.ok;     fl = blend_color(t.surface, t.ok, 55);     txt = t.ok; }
                else if (i == ctx.quiz.picked_slot)     { bdr = t.danger; fl = blend_color(t.surface, t.danger, 55); txt = t.danger; }
            } else if (ctx.quiz_cursor == i) { bdr = t.accent; fl = t.surface_alt; }

            ui::draw_card(8, y, 304, 30, bdr, fl, t.bg);
            ui::draw_card(14, y + 6, 18, 18, bdr, t.bg, fl);
            font::draw_line(kLet[i], 23.0f, static_cast<float>(y + 8), 0.56f, true, txt, font::Align::Center, 16.0f);
            font::draw_line(label_txt, 38.0f, static_cast<float>(y + 7), 0.58f, true, txt, font::Align::Left, 266.0f);
        }

        if (ctx.quiz.answered) {
            ui::draw_card(48, 188, 224, 20, t.accent, t.accent, t.bg);
            font::draw_line("Sonraki Soru → (A / Dokun)", 160.0f, 191.0f, 0.56f, true, ink, font::Align::Center, 214.0f);
        } else {
            font::draw_line("Dokun veya ↑/↓ + A · Y: Dondur (uzun: Pergel) · X: 12-Der", 160.0f, 193.0f, 0.46f, false, t.text_muted, font::Align::Center, 306.0f);
        }
        return;
    }

    bool is_tests = (ctx.practice_sub == PracticeSub::Tests);
    ui::draw_card(8,   30, 148, 20, is_tests ? t.accent : t.border, is_tests ? t.accent : t.surface, t.bg);
    ui::draw_card(164, 30, 148, 20, !is_tests ? t.accent : t.border, !is_tests ? t.accent : t.surface, t.bg);
    font::draw_line("Testler (4 Mod)",    82.0f,  34.0f, 0.54f, is_tests,  is_tests ? ink : t.text_secondary, font::Align::Center, 140.0f);
    font::draw_line("Uygulama (4 Sim.)", 238.0f, 34.0f, 0.54f, !is_tests, !is_tests ? ink : t.text_secondary, font::Align::Center, 140.0f);

    if (is_tests) {
        char wlbl[32];
        std::snprintf(wlbl, sizeof(wlbl), "Yanlış (%d)", ctx.stats.wrong_pool_count());
        const char* sc_lbl[4] = {"Tümü (80)", "Ritim", "12-Der", wlbl};
        for (int s = 0; s < 4; ++s) {
            bool act = (static_cast<int>(ctx.quiz_scope) == s);
            int sx = 8 + s * 76;
            ui::draw_card(sx, 54, 74, 18, act ? t.accent : t.border, act ? t.accent_subtle : t.surface, t.bg);
            font::draw_line(sc_lbl[s], static_cast<float>(sx + 37), 57.0f, 0.46f, act, act ? t.accent : t.text_secondary, font::Align::Center, 70.0f);
        }

        struct TCard { const char* title; const char* sub; Color clr; };
        TCard cards[4] = {
            {"Ritim & EKG Tanı (10 Soru)",     "80 EKG havuzu · Seçili kapsamla pratik",      t.accent},
            {"Klinik Vaka Sınavı (24 Vaka)",   "Öykü + vital + canlı EKG -> ilk yönetim!",    t.warn},
            {"Kardiyak İlaçlar Testi (24)",    "Kontrendikasyon, antidot & ilk seçenek!",     t.ok},
            {"Acil Nöbet (90 sn · 3 Can)",     "Kritik acil EKG refleksi · Rekor takibi",     t.danger}
        };
        for (int i = 0; i < 4; ++i) {
            int y = 76 + i * 32;
            bool sel = (ctx.quiz_cursor == i);
            ui::draw_card(8, y, 304, 29, sel ? cards[i].clr : t.border, sel ? t.surface_alt : t.surface, t.bg);
            ui::fill_rect(9, y + 3, 3, 23, cards[i].clr);
            font::draw_line(cards[i].title, 18.0f, static_cast<float>(y + 3),  0.58f, true, t.text_primary, font::Align::Left, 236.0f);
            font::draw_line(cards[i].sub,   18.0f, static_cast<float>(y + 16), 0.44f, false, t.text_muted, font::Align::Left, 240.0f);
            font::draw_line("Başla →",      304.0f, static_cast<float>(y + 8), 0.50f, true, cards[i].clr, font::Align::Right, 54.0f);
        }
    } else {
        struct HCard { const char* title; const char* sub; Color clr; };
        HCard cards[4] = {
            {"Elektrot Yerleştirme (10 + Özel)","Göğüs & sırt (V4R/V7-V9) · IEC renkleri",    t.accent},
            {"Mavi Kod / Defibrilatör",         "Nabız bak · SYNC · 200J Şarj · L+R Şokla!",  t.danger},
            {"Stetoskop Oskültasyon",           "4 odakta canlı S1/S2 & üfürüm dinle -> Tanı",t.ecg_caliper},
            {"Hastayı Stabilize Et (3 Hamle)",  "Şok & HT krizini ilaç/sıvıyla hedefe getir", t.ok}
        };
        for (int i = 0; i < 4; ++i) {
            int y = 56 + i * 36;
            bool sel = (ctx.quiz_cursor == i);
            ui::draw_card(8, y, 304, 33, sel ? cards[i].clr : t.border, sel ? t.surface_alt : t.surface, t.bg);
            ui::fill_rect(9, y + 4, 3, 25, cards[i].clr);
            font::draw_line(cards[i].title, 18.0f, static_cast<float>(y + 4),  0.60f, true, t.text_primary, font::Align::Left, 238.0f);
            font::draw_line(cards[i].sub,   18.0f, static_cast<float>(y + 18), 0.46f, false, t.text_muted, font::Align::Left, 244.0f);
            font::draw_line("Aç →",         304.0f, static_cast<float>(y + 10),0.54f, true, cards[i].clr, font::Align::Right, 44.0f);
        }
    }
}

} // namespace app_ui
} // namespace ekg3ds
