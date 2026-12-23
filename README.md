# EKG3DS v3.0 Final — Nintendo 3DS İnteraktif EKG, Dolaşım, İlaç ve Klinik Simülasyon Konsolu

Nintendo 3DS (Old 3DS · 2DS · New 3DS) için sıfırdan tasarlanmış, **%100 tuş ve %100 dokunmatik** kontrollü, gerçek zamanlı **60 FPS 12-Derivasyon EKG Monitörü, Kardiyoloji/Dolaşım Atlası, Çoklu Durum Labı ve İnteraktif Klinik Pratik** uygulaması.

---

## 4 Temiz Ana Sekme (`Atlas` · `Kütüphane` · `Lab` · `Pratik`)

1. **`Atlas` (39 Modül + 22 Kardiyak İlaç):**
   * **EKG (13):** Aksiyon Potansiyeli (Faz 0–4), İleti Sistemi, Dipol/Einthoven, **EKG Elektrot Yerleşimi & IEC/AHA Renkleri (`V1–V6 · V4R · V7–V9`)**, 3 Aritmi Mekanizması, 7 Adım Okuma, Kağıt/Kalibrasyon Tuzakları, Aks & Geçiş Zonu Rotasyonu, Normal Aralıklar, Koroner Harita, İskemi/Nekroz, Brugada 4 Adım, Kırmızı Bayraklar.
   * **Anatomi (14):** Canlı **Wiggers Diyagramı**, **Kalp Sesleri (`S1–S4` & S2 Çiftleşmesi)**, **Oskültasyon & Dinamik Manevralar (Carvallo/Valsalva/Çömelme/Handgrip)**, **6 Kapak Patolojisi & Canlı Fonokardiyogram** (*AD, AY, MD, MY, TY, HKMP*), Odacıklar, Koroner Dominans, Frank-Starling, Debi/EF, Perikard/Tamponad.
   * **Dolaşım (12):** $BP = CO \times SVR$ & Poiseuille, Baroreseptör/Otonom, RAAS/ADH/ANP/NO, Starling Kapiller, HT Evreleri/Acilleri, 4 Şok Tipi, **Efor/Holter/Senkop**, **5 Tek-Ekran ACLS Acil Protokolü**.
   * **İlaçlar (22):** Tüm temel antiaritmik, vazopressör, inotrop (**Dobutamin/Dopamin**), antihipertansif, antiagregan, antikoagülan ve antidotlar (*Hedef · EKG · Tansiyon · Kritik Uyarı* + `Lab'da Dene`).
2. **`Kütüphane` (80 Klinik EKG + 10 Yan Yana `Kıyasla` Çifti):**
   * 9 kategoride eksiksiz vaka kütüphanesi (*RA–LA Ters Bağlama, Dekstrokardi, HKMP, ARVC Epsilon, Serebral T, Kısa QT, Pacemaker Undersensing, LMCA aVR↑, Sgarbossa, Wellens, de Winter* dahil).
   * Her vakada **`Klinik` | `Mekanizma`** 2 sekmeli cep kartı, `I..V6`, `12-Der`, canlı dalga etiketleri ve **10 ayırıcı tanı çiftinde yan yana canlı A vs. B kıyaslama**.
3. **`Lab` (`EKG + İlaç` · `Tansiyon` · `Araçlar`):**
   * **EKG + İlaç Labı:** `Ritim + Ek Patoloji + İlaç + Artefakt (Temiz / Kas / 50 Hz / Bazal Kayma) + K+ + ST` kombinasyonlarını birleştir, zaman hizalı **Aksiyon Potansiyeli** izle.
   * **Tansiyon Labı:** 7 senaryo + 4 parametre + **7 ilaç (Dobutamin dahil)** + canlı Arteriyel Basınç dalgası.
   * **Araçlar:** 12-Der Duvar/Koroner Haritası · 360° Aks Çarkı · Bazett/Fridericia QTc · 4 Algoritmalı Karar Pusulası.
4. **`Pratik` (`[Testler]` · `[Uygulama]`):**
   * **Testler (4 Mod):** Ritim & EKG Tanı (`Tümü / Ritim / 12-Der / Yanlışlarım`) · **24 Klinik Vaka Sınavı** · **24 İlaç & Etkileşim Testi** · **Acil Nöbet (90 sn · 3 Can)**.
   * **Uygulama (4 İnteraktif Simülasyon):** **Elektrot Yerleştirme** (Standart 10 Prob + Özel `V4R/V7–V9`) · **Mavi Kod / Defibrilatör** (`ndsp` şarj/şok sesi + `L+R` şok!) · **Stetoskop Oskültasyon** (4 odakta canlı `ndsp` S1/S2 & üfürüm) · **Hastayı Stabilize Et** (3 hamlede MAP & debi hedefi).

---

## Tuş Kısayolları (Old 3DS / 2DS / New 3DS)

* **`L` / `R`** *(veya `ZL`/`ZR`)*: 4 Ana Sekme arası geçiş
* **`D-Pad ↑/↓`**: Liste / satır / metin kaydır · **`D-Pad ←/→`**: Alt sekme / kategori / değer (`-`/`+`)
* **`Y` (Kısa Bas)**: Şeridi **Dondur / Oynat** · **`Y` (Uzun Bas)**: **2D Pergeli** aç (`ms` + `mm/mV` + `0 mV` hat)
* **`Circle Pad`**: Dondurulmuş kâğıtta ileri/geri kaydırma (*Paper Scrubbing*) & prob/stetoskop imleci
* **`X`**: `12-Der ↔ Tek Şerit` / Sıfırla · **`SELECT`**: Global Arama · **`START`**: Ayarlar (12 Tema · 3 Izgara · Etiket · Kısayollar)

---

## Codespaces Tek Komutla GitHub Derleme (`.3dsx` & `.cia`)

```bash
unzip -oq EKG3DS-v3.0-Final.zip -d _tmp_ekg && \
cp -a _tmp_ekg/EKG3DS/. . && \
rm -rf _tmp_ekg EKG3DS-v3.0-Final.zip scripts/__pycache__ && \
make test && make test-clean && \
git add -A && \
git commit -m "EKG3DS v3.0 Final" && \
git push
```

GitHub **Actions** tamamlanınca **Artifacts → `EKG3DS-v3.0-Final`** içinden `EKG3DS.cia` (FBI ile kur) veya `EKG3DS.3dsx` dosyasını indir.
