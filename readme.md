# An Evidence-Aware Adaptive Framework for Multi-Source Agricultural State Estimation and Explainable Crop Suitability Under Temporal Drift

Official reproducibility repository for the *International Journal of Intelligent Engineering and Systems (IJIES)* study evaluating semantic data harmonization, uncertainty-aware agricultural state estimation, explainable crop-suitability screening, and prequential temporal drift adaptation in **Kachchh, Gujarat, India**.

## Repository Structure

```text
├── notebooks/
│   ├── 01_Data_Harmonization_and_State_Estimation.ipynb   # Objective 1 & Objective 2
│   └── 02_Crop_Suitability_and_Temporal_Adaptation.ipynb  # Objective 3 & Objective 4
├── iot_pipeline/
│   ├── wokwi_esp32.ino        # ESP32 virtual sensor MQTT publisher
│   ├── diagram.json           # Wokwi ESP32 + dual potentiometer circuit diagram
│   ├── nodered_flow.json      # Node-RED MQTT-to-HTTP bridge
│   ├── fastapi_ingest.py      # Provenance-tagged FastAPI ingestion endpoint
│   └── iot_evidence_log.jsonl # Captured live telemetry log (provenance="simulated_iot")
├── data/
│   └── profiles/
│       └── crop_requirements.json   # ICAR / AAU / SDAU agronomic tier weights
├── outputs/
│   ├── tables/                # Reproducible CSV results matching Tables 2–6
│   └── figures/               # High-DPI publication figures (Fig. 2 – Fig. 8)
├── requirements.txt
└── README.md
```

## Quick Start (Google Colab or Local Python)

1. **Install Dependencies:**
   ```bash
   pip install -r requirements.txt
   ```

2. **Prepare Raw Datasets:**
   Place the raw Kachchh Soil Health Card (`2023–2025`), Census village spatial reference, SoilGrids 2.0 (`0–15 cm`), NASA POWER daily weather (`1997–2012`, `2023–2025`), and historical crop production (`1997–2012`) files inside `data_raw/`.

3. **Run Objective 1 & Objective 2 (`notebooks/01_Data_Harmonization_and_State_Estimation.ipynb`):**
   * Computes within-nutrient category shares (`20,976` village-year-nutrient groups across `1,748` village-year states) and constructs feature representations `S0` (12 features), `S1` (19 features), and `S2` (25 features).
   * Fits leak-free 8-component PCA (`86.4%` cumulative variance) strictly on `2023–24` training states (`N = 871`) and evaluates Random Forest vs. Ordinary Least Squares reconstruction on `2024–25` test states (`N = 877`, **Table 2**: `Test RMSE = 0.6843`, `Test R² = 0.5991` for `S1`).
   * Computes ensemble predictive uncertainty and controlled `20%` masking robustness diagnostics (**Table 3**).

4. **Run Objective 3 & Objective 4 (`notebooks/02_Crop_Suitability_and_Temporal_Adaptation.ipynb`):**
   * Trains the historical crop-weather log-yield model (`1997–2012`, **Table 4**: `81.25%` top-1 cohort ranking accuracy vs. `56.25%` baseline).
   * Executes progressive geometric crop-suitability screening (`B0` -> `B3`), `500`-run Monte Carlo weight sensitivity audit, and `10`-crop integrated screening (**Table 5**).
   * Evaluates prequential Wasserstein drift detection (`τ = 0.15`, `10` random seeds, **Table 6**) and fixed-medoid TreeSHAP Explanation Stability Index (`ESI`).

5. **Run the Virtual IoT Ingestion Pathway (`iot_pipeline/`):**
   * Load `wokwi_esp32.ino` and `diagram.json` in [Wokwi](https://wokwi.com) to stream simulated soil pH and soil moisture payloads over MQTT.
   * Run `uvicorn fastapi_ingest:app --host 127.0.0.1 --port 8000` to ingest incoming JSON packets tagged with `provenance="simulated_iot"` and `train_eligible=False`.

## Citation

If you use this codebase or processed data profiles, please cite our *IJIES* article:

> B. Nakhuva and P. Gite, "An Evidence-Aware Adaptive Framework for Multi-Source Agricultural State Estimation and Explainable Crop Suitability Under Temporal Drift," *International Journal of Intelligent Engineering and Systems (IJIES)*, 2026.