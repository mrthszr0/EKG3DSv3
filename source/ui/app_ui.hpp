#pragma once

#include "../audio/audio.hpp"
#include "../core/cardio_atlas.hpp"
#include "../core/ecg_catalog.hpp"
#include "../core/ecg_engine.hpp"
#include "../core/ecg_models.hpp"
#include "../core/quiz_engine.hpp"
#include "../input/input.hpp"
#include "../storage/storage.hpp"
#include "font.hpp"
#include "primitives.hpp"
#include "theme.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace ekg3ds {

enum class UiModal : uint8_t {
    None         = 0,
    Settings     = 1,
    GlobalSearch = 2,
    Caliper      = 3,
    ControlsHelp = 4
};

enum class LabSubMode : uint8_t {
    ComboEcg = 0,
    BloodP   = 1,
    Tools    = 2
};

enum class QuickToolKind : uint8_t {
    WallMap = 0,
    Axis    = 1,
    Qtc     = 2,
    Compass = 3
};

enum class PracticeSub : uint8_t {
    Tests   = 0,
    HandsOn = 1
};

enum class HandsOnMode : uint8_t {
    None        = 0,
    Electrode   = 1,
    CodeBlue    = 2,
    Stethoscope = 3,
    Stabilize   = 4
};

struct CaliperState {
    CaliperMode mode     = CaliperMode::DualBox;
    int         x1       = 114;
    int         x2       = 194;
    int         y1       = 78;
    int         y2       = 118;
    int         active_h = 0;
};

struct ElectrodeSim {
    bool special_set    = false;
    int  step           = 0;
    int  cur_x          = 160;
    int  cur_y          = 120;
    int  correct        = 0;
    int  attempts       = 0;
    bool show_hints     = true;
    bool finished       = false;
    bool last_wrong     = false;
    int  placed_x[10]{};
    int  placed_y[10]{};
    bool placed_ok[10]{};
    std::string feedback;
};

struct CodeBlueSim {
    int  scenario_idx   = 0;
    bool pulse_checked  = false;
    bool sync_on        = false;
    bool charged        = false;
    bool pacing_on      = false;
    int  charge_frames  = 0;
    int  shock_flash    = 0;
    bool resolved       = false;
    bool success        = false;
    int  cursor         = 0;
    std::string feedback;
};

struct StethoSim {
    int   case_idx      = 0;
    int   cur_x         = 156;
    int   cur_y         = 110;
    float proximity     = 0.25f;
    bool  choosing_dx   = false;
    int   dx_cursor     = 0;
    bool  answered      = false;
    bool  correct       = false;
    int   score         = 0;
    int   total         = 0;
    std::string feedback;
};

struct StabilizeSim {
    int       case_idx   = 0;
    HemoState hemo{};
    int       moves_left = 3;
    int       cursor     = 0;
    bool      finished   = false;
    bool      won        = false;
    std::string feedback;
};

struct UiContext {
    AppConfig   config{};
    UserStats   stats{};
    InputState  input{};
    std::string storage_root = storage::kDefaultRoot;

    bool        should_exit   = false;
    bool        ptmu_ready    = false;
    bool        dirty_save    = false;
    uint32_t    frame_tick    = 0;
    uint8_t     battery_level = 5;
    bool        charging      = false;
    int         clock_hour    = 12;
    int         clock_min     = 0;

    double      sim_time      = 0.0;
    bool        frozen        = false;
    int         pulse_flash   = 0;
    int64_t     last_sec_tick = 0;

    int         y_hold_frames = 0;
    bool        y_long_fired  = false;

    MainTab     active_tab    = MainTab::Library;
    UiModal     modal         = UiModal::None;
    int         modal_cursor  = 0;
    int         modal_scroll  = 0;

    AtlasGroup  atlas_group   = AtlasGroup::EcgBasics;
    int         atlas_cursor  = 0;
    int         atlas_scroll  = 0;
    bool        atlas_detail  = false;
    int         atlas_pt_scr  = 0;

    int         lib_cat       = -1;
    int         lib_cursor    = 0;
    int         lib_scroll    = 0;
    bool        lib_12lead    = false;
    bool        lib_show_info = false;
    bool        lib_info_mech = false;
    bool        lib_compare   = false;
    int         compare_idx   = 0;
    LeadId      lib_lead      = LeadId::II;
    size_t      active_pat_idx = 0;

    LabSubMode    lab_sub       = LabSubMode::ComboEcg;
    int           lab_cursor    = 0;
    ComboLabState combo_lab{};
    HemoState     hemo{};

    QuickToolKind quick_tool    = QuickToolKind::WallMap;
    int           wall_lead_idx = 1;
    int           axis_i_sign   = 1;
    int           axis_avf_sign = 1;
    int           qtc_qt_ms     = 410;
    int           qtc_bpm       = 72;
    int           compass_tree  = 0;
    int           compass_node  = 0;

    PracticeSub   practice_sub  = PracticeSub::Tests;
    HandsOnMode   hands_on      = HandsOnMode::None;
    QuizSession   quiz{};
    QuizScope     quiz_scope    = QuizScope::All;
    int           quiz_cursor   = 0;

    ElectrodeSim  elec_sim{};
    CodeBlueSim   code_sim{};
    StethoSim     stetho_sim{};
    StabilizeSim  stab_sim{};

    CaliperState           caliper{};
    std::string            search_query;
    std::vector<SearchHit> search_hits;

    std::string toast_msg;
    uint32_t    toast_frames = 0;

    void show_toast(const std::string& msg) {
        toast_msg    = msg;
        toast_frames = 110;
    }

    std::vector<size_t> atlas_items_in_group() const {
        std::vector<size_t> out;
        if (atlas_group == AtlasGroup::Drugs) {
            for (size_t i = 0; i < kDrugCount; ++i) out.push_back(i);
            return out;
        }
        for (size_t i = 0; i < kAtlasTopicCount; ++i) {
            if (kAtlasTopics[i].group == atlas_group) out.push_back(i);
        }
        return out;
    }

    const AtlasTopic* current_atlas_topic() const noexcept {
        if (atlas_group == AtlasGroup::Drugs) return nullptr;
        auto items = atlas_items_in_group();
        if (items.empty()) return &kAtlasTopics[0];
        size_t idx = items[static_cast<size_t>(std::clamp(atlas_cursor, 0, static_cast<int>(items.size()) - 1))];
        return &kAtlasTopics[idx];
    }

    const DrugCard* current_drug_card() const noexcept {
        if (atlas_group != AtlasGroup::Drugs) return nullptr;
        size_t idx = static_cast<size_t>(std::clamp(atlas_cursor, 0, static_cast<int>(kDrugCount) - 1));
        return &kDrugCards[idx];
    }

    const EcgPattern& current_display_pattern() const noexcept {
        if (active_tab == MainTab::Atlas) {
            if (const auto* tp = current_atlas_topic()) {
                if (const auto* p = find_pattern_by_id(tp->demo_pattern_id)) return *p;
            }
            return kEcgCatalog[0];
        }
        if (active_tab == MainTab::Practice && quiz.active) {
            if (const auto* p = find_pattern_by_id(quiz.current.correct_id)) return *p;
        }
        return get_pattern_by_index(active_pat_idx);
    }

    bool current_use_12lead() const noexcept {
        if (modal == UiModal::Caliper) return false;
        if (active_tab == MainTab::Library && lib_compare) return false;
        if (active_tab == MainTab::Atlas) {
            const auto* tp = current_atlas_topic();
            return tp && tp->visual == AtlasVisual::Ecg12Lead;
        }
        if (active_tab == MainTab::Practice && quiz.active) {
            return quiz.current.force_12lead || lib_12lead;
        }
        if (active_tab == MainTab::Lab) return false;
        return lib_12lead;
    }

    LeadId current_lead() const noexcept {
        if (active_tab == MainTab::Library) return lib_lead;
        if (active_tab == MainTab::Lab && lab_sub == LabSubMode::ComboEcg) {
            return engine::resolve_combo_lab(combo_lab).pat.showcase_lead;
        }
        return current_display_pattern().showcase_lead;
    }
};

namespace app_ui {

inline const char* urgency_name_tr(Urgency u) noexcept {
    if (u == Urgency::Critical) return "ACİL";
    if (u == Urgency::Caution)  return "DİKKAT";
    return "NORMAL";
}

inline Color urgency_color(Urgency u, const ThemeTokens& t) noexcept {
    if (u == Urgency::Critical) return t.danger;
    if (u == Urgency::Caution)  return t.warn;
    return t.ok;
}

inline const char* gain_label(uint8_t g) noexcept {
    if (g == 0) return "5 mm/mV";
    if (g == 2) return "20 mm/mV";
    return "10 mm/mV";
}

void init(UiContext& ctx, const std::string& root_dir);
void shutdown(UiContext& ctx);
void on_suspend(UiContext& ctx);
void update(UiContext& ctx);
void render_top(const UiContext& ctx, int stereo_px = 0);
void render_bottom(const UiContext& ctx);

void persist_if_dirty(UiContext& ctx);
void open_caliper(UiContext& ctx);
void jump_to_library_pattern(UiContext& ctx, size_t cat_idx);
void launch_hands_on(UiContext& ctx, HandsOnMode mode);

void update_lab_tab(UiContext& ctx);
void render_lab_tab(const UiContext& ctx, const ThemeTokens& t);

void update_practice_tab(UiContext& ctx);
void render_practice_tab(const UiContext& ctx, const ThemeTokens& t);
void render_practice_top(const UiContext& ctx, const ThemeTokens& t);
void render_phono_top(const UiContext& ctx, MurmurType murmur, const char* title, const char* subtitle, float prox, const ThemeTokens& t);
void render_electrode_atlas_top(const UiContext& ctx, const ThemeTokens& t);

void draw_strip_border(int x, int y, int w, int h, Color c);
void render_single_strip_public(
    const UiContext& ctx, const EcgPattern& pat, LeadId lead,
    double extra_st, double k_meq, ArtifactMode art,
    int x, int y, int w, int h, const ThemeTokens& t,
    bool hide_bpm, bool draw_caliper, bool allow_labels
);
void draw_torso_diagram(int ox, int oy, bool back_view, bool show_guides, const ThemeTokens& t);

} // namespace app_ui
} // namespace ekg3ds
