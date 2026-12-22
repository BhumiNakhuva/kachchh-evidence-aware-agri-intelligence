# An Evidence-Aware Adaptive Framework for Multi-Source Agricultural State Estimation and Explainable Crop Suitability Under Temporal Drift

Official code, harmonized audit artifacts, and reproducible evaluation notebooks accompanying the manuscript submitted to the *International Journal of Intelligent Engineering and Systems (IJIES)*:

> **Title:** An Evidence-Aware Adaptive Framework for Multi-Source Agricultural State Estimation and Explainable Crop Suitability Under Temporal Drift  
> **Authors:** Bhumi H. Nakhuva, Harikrishna B. Jethva  
> **Target Region:** Kachchh District, Gujarat, India (Agro-Climatic Zone-V, North-West Arid Zone)

---

## Repository Structure

```text
kachchh-evidence-aware-agri-intelligence/
├── README.md
├── requirements.txt
├── notebooks/
│   ├── 01_Data_Harmonization_and_State_Estimation.ipynb
│   └── 02_Crop_Suitability_and_Temporal_Adaptation.ipynb
├── data/
│   ├── harmonized/
│   │   ├── village_year_states_S0_S1_S2.csv
│   │   ├── shc_soilgrids_linked_1514.csv
│   │   ├── historical_crop_weather_280.csv
│   │   └── historical_sequence_295.csv
│   └── iot_simulation/
│       └── wokwi_esp32_sample_payloads.jsonl
└── outputs/
    ├── tables/
    │   ├── table2_state_estimation_performance.csv
    │   ├── table3_state_estimation_uncertainty.csv
    │   ├── table4_historical_crop_weather.csv
    │   ├── table5_cohort_top_rank.csv
    │   ├── table7_integrated_suitability.csv
    │   ├── table8_temporal_adaptation.csv
    │   ├── table_prequential_audit_2004_2012.csv
    │   ├── table_reconstructed_vs_original_screening.csv
    │   └── explanation_stability_transitions.csv
    └── figures/
        ├── Fig2_State_Estimation_Performance.png
        ├── Fig3_Uncertainty_Analysis.png
        ├── Fig4_SHC_SoilGrids_pH_Consistency.png
        ├── Fig5_Evidence_Integration_Ablation.png
        ├── Fig6_Crop_Suitability_Ranking.png
        ├── Fig7_Temporal_Adaptation_Performance.png
        └── Fig8_Explanation_Stability.png
```

---

## Reproducible Pipeline Overview

### 1. `01_Data_Harmonization_and_State_Estimation.ipynb`
* **Semantic & Spatiotemporal Harmonization:** Aggregates $50,830$ raw Soil Health Card (SHC) categorical records across 12 soil attributes into $20,976$ village-year-nutrient groups and $1,748$ village-year states (`2023-24` and `2024-25`). Separates continuous dominant-category shares $S_0 \in [0, 1]^{12}$ from ordinal agronomic tier metadata $O_0 \in \{1, 2, 3\}^{12}$, empirical quality descriptors $Q_1\text{--}Q_7$ ($|S_1| = 19$), and SoilGrids 2.0 0–15 cm spatial context ($|S_2| = 25$).
* **Leakage-Free State Estimation (`Table 2`, `Fig. 2`):** Fits standardization, mean imputation, and an 8-component PCA ($87.71\%$ cumulative explained variance) strictly on the `2023-24` training split ($N = 871$) and evaluates on `2024-25` ($N = 877$) across **Clean**, **20% Masked**, and **20% Masked + Perturbed ($\sigma = 0.10$)** regimes with frozen pre-mask quality descriptors.
* **Epistemic Uncertainty (`Table 3`, `Fig. 3`):** Evaluates ensemble predictive standard deviation across 300 Random Forest trees against vector-level Euclidean reconstruction error ($\rho = 0.6673$ for $S_0$, $\rho = 0.6828$ for $S_1$, and $\rho = 0.6804$ for $S_2$).

### 2. `02_Crop_Suitability_and_Temporal_Adaptation.ipynb`
* **Historical Crop–Weather Modeling (`Table 4`, `Table 5`):** Evaluates a Random Forest regressor (`n_estimators=250, max_depth=10, min_samples_leaf=3`) across $N = 280$ complete historical records ($130$ train `1997–2003` / $71$ validation `2004–2007` / $79$ test `2008–2012`) and audits top-rank cohort identification across all $M = 16$ populated `(Year, Season)` test cohorts ($13/16 = 81.25\%$ vs. $9/16 = 56.25\%$ baseline).
* **Cross-Source pH Consistency (`Fig. 4`):** Audits village-level SHC pH categories against SoilGrids 2.0 spatial estimates across $1,514$ linked records ($65.65\%$ exact agreement, $65.73\%$ balanced accuracy).
* **Inverse-PCA Simplex Decoding & Crop Suitability (`Table 7`, `Table 10`, `Fig. 5`, `Fig. 6`):** Verifies sequential evidence integration ($B_0 \rightarrow B_3$: $0.8189 \rightarrow 0.5350$), compares original SHC screening against inverse-PCA reconstructed states ($\text{MAD} = 0.0002$, Pearson $r = 0.9998$), and ranks 10 benchmark crops via the geometric suitability index $I(c,s,t) = \sqrt{H_c \cdot C(c,s,t)}$ (`Wheat (irrigated) = 0.5161` down to `Moth Bean = 0.1667`).
* **Prequential Drift Adaptation & TreeSHAP Stability (`Table 8`, `Table 9`, `Fig. 7`, `Fig. 8`):** Evaluates expanding-window prequential adaptation across $N = 295$ historical records ($T_0 = 120$, $N_{\text{eval}} = 175$) using $[0,1]$-scaled multivariate Wasserstein drift detection ($\tau = 0.15$). `Drift-Triggered Adaptation (K=3)` achieves $\text{RMSE} = 0.4338$ and $R^2 = 0.8140$ ($86.6\%$ of biannual $R^2$ gain and $98.1\%$ of matched-budget $R^2$ gain), while maintaining an $L_2$-normalized Explanation Stability Index ($\text{ESI} \in [0.9177, 0.9449]$) over $100$ fixed $k$-means medoids.

---

## Quickstart

### Local Execution
```bash
git clone https://github.com/BhumiNakhuva/kachchh-evidence-aware-agri-intelligence.git
cd kachchh-evidence-aware-agri-intelligence
pip install -r requirements.txt
jupyter notebook
```
Run `notebooks/01_Data_Harmonization_and_State_Estimation.ipynb` followed by `notebooks/02_Crop_Suitability_and_Temporal_Adaptation.ipynb`. Both notebooks automatically resolve relative repository paths when cloned locally and fall back to Google Drive paths when run in Google Colab.

### Notes on Data & Simulated IoT Telemetry
* **Public Data Sources:** Soil Health Card (SHC) portal (Government of India), ISRIC SoilGrids 2.0 (250 m spatial soil grids), Directorate of Economics and Statistics (DES) / ICRISAT district crop statistics, and NASA POWER agro-climatology.
* **Simulated IoT Payloads:** Files in `data/iot_simulation/` contain synthetic Wokwi ESP32 JSON payloads (`{"farm_id":"F001","soil_ph":6.20,"soil_moisture":65}`) used solely to validate schema ingestion and are strictly excluded from model training and evaluation.

---

## Citation

```bibtex
@article{Nakhuva2027EvidenceAware,
  author  = {Nakhuva, Bhumi H. and Jethva, Harikrishna B.},
  title   = {An Evidence-Aware Adaptive Framework for Multi-Source Agricultural State Estimation and Explainable Crop Suitability Under Temporal Drift},
  journal = {International Journal of Intelligent Engineering and Systems},
  year    = {2027},
  note    = {Manuscript ID: 20267076}
}
```

### Methodological Notes (4th Revision Alignment)
- **State Estimation (Table 2):** Clean-fit Direct PCA and Clean-fit OLS (`S0`) recover the exact same affine mapping and are reported as `Direct PCA / Clean-fit OLS (S0)`. The noise-bounded linear baseline is a separate `Denoising OLS (S0, trained on corrupted inputs)` model. All seven quality descriptors (`Q1`–`Q7`) in `S1` are recomputed strictly from unmasked attributes after masking (zero leakage).
- **Crop Suitability (Eq. 8 & Table 6):** Historical compatibility `H_c` uses floor-bounded min–max normalization: `H_c = 0.1 + 0.9 * (y_bar - y_min) / (y_max - y_min)` in `[0.1, 1.0]`. Soil pH uses the single SHC `Alkaline (>7.5)` category without subdividing `7.5–8.2`.
- **Temporal Adaptation (Tables 8–9 & Fig. 7):** Evaluation (2004–2012) follows a **retrospective end-of-season conditional (hindcast)** prequential protocol using realized seasonal weather before harvest label release (`Oct 31` Kharif; `Mar 31, t+1` Rabi). The 3-update periodic comparator (`Periodic 3-Update (K=3)`) is an **unequal-budget** comparison against the 2 effective in-horizon drift-triggered updates (+1 terminal post-horizon audit trigger in 2012).
