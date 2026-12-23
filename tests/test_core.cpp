#include "core/cardio_atlas.hpp"
#include "core/ecg_catalog.hpp"
#include "core/ecg_engine.hpp"
#include "core/ecg_models.hpp"
#include "core/quiz_engine.hpp"
#include "storage/storage.hpp"
#include "ui/theme.hpp"

#include <cassert>
#include <cmath>
#include <cstdio>
#include <string>
#include <unordered_set>

using namespace ekg3ds;

static int g_tests = 0;

#define RUN_TEST(fn) do { \
    fn(); \
    ++g_tests; \
    std::printf("[PASS] %s\n", #fn); \
} while (0)

static void test_catalog_80_atlas_39_drugs_22_and_banks() {
    assert(kCatalogSize == 80);
    std::unordered_set<uint16_t> seen_ids;
    int cat_counts[kCategoryCount] = {};

    for (const auto& p : kEcgCatalog) {
        assert(p.id != 0 && seen_ids.insert(p.id).second);
        assert(p.name_tr && p.name_tr[0] != '\0');
        assert(p.criteria && p.criteria[0] != '\0');
        assert(p.clue && p.clue[0] != '\0');
        assert(p.action && p.action[0] != '\0');
        assert(p.mechanism && p.mechanism[0] != '\0');
        assert(p.causes && p.causes[0] != '\0');
        assert(p.differential && p.differential[0] != '\0');
        ++cat_counts[static_cast<int>(p.category)];
        for (int i = 0; i < 3; ++i) {
            assert(p.distractors[i] != p.id);
            assert(find_pattern_by_id(p.distractors[i]) != nullptr);
        }
    }
    for (int c = 0; c < kCategoryCount; ++c) assert(cat_counts[c] >= 4);

    assert(kComparePairCount == 10);
    for (const auto& cp : kComparePairs) {
        assert(find_pattern_by_id(cp.id_a) != nullptr && find_pattern_by_id(cp.id_b) != nullptr);
    }

    assert(kAtlasTopicCount == 39 && kDrugCount == 22 && kDecisionTreeCount == 4);
    for (const auto& tp : kAtlasTopics) {
        assert(tp.point_count >= 5 && tp.point_count <= 6);
        assert(find_pattern_by_id(tp.demo_pattern_id) != nullptr);
    }
    assert(kCaseBankSize == 24 && kDrugBankSize == 24);
    for (const auto& ci : kCaseBank) assert(find_pattern_by_id(ci.pattern_id) != nullptr && ci.correct_idx < 4);
    for (const auto& di : kDrugBank) assert(find_pattern_by_id(di.pattern_id) != nullptr && di.correct_idx < 4);
}

static void test_12lead_80_ecgs_artifacts_wiggers_and_phono() {
    for (const auto& pat : kEcgCatalog) {
        for (int ld = 0; ld < kLeadCount; ++ld) {
            for (int s = 0; s < 12; ++s) {
                double v = engine::sample_mv(pat, static_cast<LeadId>(ld), 0.14 * s);
                assert(std::isfinite(v) && std::abs(v) < 8.0);
            }
        }
    }

    const EcgPattern& rala = *find_pattern_by_id(73);
    const EcgPattern& dext = *find_pattern_by_id(74);
    auto g_rala_avr = engine::compute_lead_gains(rala, LeadId::aVR);
    auto g_rala_v5  = engine::compute_lead_gains(rala, LeadId::V5);
    auto g_dext_v5  = engine::compute_lead_gains(dext, LeadId::V5);
    assert(g_rala_avr.r_gain > 0.80 && g_rala_v5.r_gain > 1.0 && g_dext_v5.r_gain < 0.35);

    const EcgPattern& lmca = *find_pattern_by_id(80);
    assert(engine::compute_lead_gains(lmca, LeadId::aVR).st_mv > 0.20);
    assert(engine::compute_lead_gains(lmca, LeadId::V5).st_mv < -0.18);

    for (int a = 1; a < kArtifactModeCount; ++a) {
        double energy = 0.0;
        for (int i = 0; i < 40; ++i) energy += std::abs(engine::sample_artifact_mv(static_cast<ArtifactMode>(a), i * 0.005));
        assert(energy > 0.5);
    }

    for (int m = 0; m < kMurmurCount; ++m) {
        double peak = 0.0;
        for (int i = 0; i < 80; ++i) peak = std::max(peak, engine::sample_phono_env(0.35 + i * 0.01, static_cast<MurmurType>(m), 72.0, 1.0));
        assert(peak >= 0.75 && peak <= 1.0);
    }
}

static void test_combo_lab_dobutamine_and_hemodynamics() {
    ComboLabState cl{};
    cl.base_rhythm = LabBaseRhythm::Svt;
    cl.drug        = LabDrug::Adenosine;
    ResolvedLab r1 = engine::resolve_combo_lab(cl);
    assert(r1.pat.rhythm == RhythmMode::Regular && r1.pat.bpm < 100);

    HemoState hs{};
    engine::apply_hemo_preset(hs, HemoPreset::CardiogenicShock);
    HemoMetrics hm_base = engine::compute_hemodynamics(hs);
    hs.drug = HemoDrug::Dobutamine;
    HemoMetrics hm_dob = engine::compute_hemodynamics(hs);
    assert(hm_dob.co_lpm > hm_base.co_lpm + 0.8f);

    engine::apply_hemo_preset(hs, HemoPreset::SepticShock);
    HemoMetrics hm_sep = engine::compute_hemodynamics(hs);
    assert(hm_sep.map < 65 && hm_sep.urgency == Urgency::Critical);
    hs.drug = HemoDrug::Norepinephrine;
    assert(engine::compute_hemodynamics(hs).map > hm_sep.map);
}

static void test_12_themes_4_quiz_modes_search_and_storage() {
    assert(kThemeCount == 12 && kGridModeCount == 3);
    for (uint8_t m = 0; m < kThemeCount; ++m) {
        ThemeTokens tok = theme::make_tokens(static_cast<ThemeMode>(m));
        assert(tok.bg != tok.text_primary && tok.ecg_bg != tok.ecg_trace);
    }

    UserStats stats{};
    QuizSession qz{};
    qz.start(QuizMode::Rhythm, QuizScope::All, 11u, stats);
    assert(qz.active && qz.current_bank_item() == nullptr && qz.submit(qz.current.correct_slot, stats));
    qz.start(QuizMode::CaseExam, QuizScope::All, 22u, stats);
    assert(qz.active && qz.current_bank_item() != nullptr && qz.submit(qz.current.correct_slot, stats));
    qz.start(QuizMode::DrugExam, QuizScope::All, 33u, stats);
    assert(qz.active && qz.current_bank_item() != nullptr && qz.submit(qz.current.correct_slot, stats));
    qz.start(QuizMode::Emergency, QuizScope::All, 44u, stats);
    assert(find_pattern_by_id(qz.current.correct_id)->urgency == Urgency::Critical);

    assert(!search::query_all("dekstrokardi").empty());
    assert(!search::query_all("dobutamin").empty());
    assert(!search::query_all("valsalva").empty());

    std::string root = "/tmp/ekg3ds_v3_test_sd";
    AppConfig cfg{};
    cfg.theme       = ThemeMode::PhilipsNavy;
    cfg.grid_mode   = GridMode::Full1mm5mm;
    cfg.show_labels = false;
    stats.toggle_favorite(75);
    assert(storage::save_all(cfg, stats, root));

    AppConfig lcfg{}; UserStats lst{};
    assert(storage::load_all(lcfg, lst, root));
    assert(lcfg.theme == ThemeMode::PhilipsNavy && !lcfg.show_labels && lst.is_favorite(75));
}

int main() {
    RUN_TEST(test_catalog_80_atlas_39_drugs_22_and_banks);
    RUN_TEST(test_12lead_80_ecgs_artifacts_wiggers_and_phono);
    RUN_TEST(test_combo_lab_dobutamine_and_hemodynamics);
    RUN_TEST(test_12_themes_4_quiz_modes_search_and_storage);
    std::printf("All %d EKG3DS v3.0 Final unit tests passed.\n", g_tests);
    return 0;
}
