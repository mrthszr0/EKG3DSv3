#pragma once

namespace ekg3ds {
namespace audio {

void init();
void exit();

void play_tick(bool enabled);
void play_confirm(bool enabled);
void play_error(bool enabled);
void play_qrs_beep(bool enabled);

// v3.0 Interactive Clinical Simulation Sounds
void play_defib_charge(bool enabled);
void play_defib_shock(bool enabled);
// murmur_kind: 0=Normal, 1=Systolic Diamond (AS/HKMP), 2=Holosystolic (MR/TR), 3=Diastolic Blow (AR), 4=Diastolic Rumble (MS)
// proximity_01: 0.25..1.0 stethoscope proximity to auscultation focus
void play_heart_cycle(bool enabled, int murmur_kind, float proximity_01);

} // namespace audio
} // namespace ekg3ds
