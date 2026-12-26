# An Evidence-Aware Adaptive Framework for Multi-Source Agricultural State Estimation and Explainable Crop Suitability Under Temporal Drift

This repository contains the reproducible code, harmonized data schemas, agronomic weight tables, and audit outputs supporting **Paper ID `20267076`** (accepted/final revision for the *International Journal of Intelligent Engineering and Systems (IJIES)*).

> **Version Note (5th-Round Final Revision):** All temporal-adaptation tables, figures, and scripts in this repository have been synchronized with the **causally ordered retrospective end-of-season conditional (hindcast) evaluation (2004–2012)** described in the final manuscript. Drift triggers in 2007 ($W_{\text{agg}} = 0.174$) and 2010 ($W_{\text{agg}} = 0.186$) take effect strictly in **2008+** and **2011+** after harvest labels become available, yielding **Drift-Triggered Adaptation ($K = 2$ effective in-horizon updates; 3 total triggers including 1 terminal audit trigger)** with Macro-Mean RMSE = **0.4569 ± 0.0095**, MAE = **0.2710 ± 0.0078**, and $R^2$ = **0.7980 ± 0.0086**.

## Repository Structure

* `notebooks/`
  * `01_Data_Harmonization_and_State_Estimation.ipynb`: Harmonizes 50,830 Kachchh SHC records (885 villages, 1,748 village-year states), computes $S_0 / S_1 / S_2$ representations, runs clean/masked/perturbed reconstruction benchmarks (Table 2), and evaluates mean-centered ensemble predictive uncertainty (`np.std(all_tree_preds, axis=0)`, Eq. 3, Table 3, Fig. 3).
  * `02_Crop_Suitability_and_Temporal_Adaptation.ipynb`: Runs historical crop–weather evaluation (Tables 4–5), contemporary $B_0$–$B_3$ crop screening (Tables 6–7, 10), and causally ordered Wasserstein drift adaptation (Tables 8–9, Figs. 7–8).
* `data/`
  * `agronomic_weights_12crops_complete.csv`: Complete crop-specific compatibility weights ($\omega_{c,i,k} \in \{0.1, 0.5, 1.0\}$) across all 12 crops and 14 evidence attributes, including **1997–2012 NASA POWER Kachchh seasonal climate normals** and numerical temperature/precipitation envelopes derived from *ICAR Handbook of Agriculture* (7th ed.) and *SDAU/AAU Zone-V Package of Practices*.
* `outputs/`
  * `tables/`: Reproducible CSV outputs for Tables 2–10 (`table8_temporal_adaptation.csv`, `table_prequential_audit_2004_2012.csv`, etc.).
  * `figures/`: Publication-ready figures (`Fig2`–`Fig8`, including updated `Fig7_Temporal_Adaptation_Performance.png`).

## Citation & Contact
* **Authors:** Bhumi Nakhuva, Pratik Gite (Parul University, Vadodara, Gujarat, India)
* **Correspondence:** bhuminakhuva11@gmail.com
* **Paper ID:** `20267076` (*IJIES*)