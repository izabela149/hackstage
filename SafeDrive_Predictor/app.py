import json
import os
import matplotlib.pyplot as plt
import pandas as pd
import seaborn as sns
import streamlit as st

from data_generator import generate_dataset
from eda import (
    plot_boxplots,
    plot_correlation_heatmap,
    plot_numeric_histograms,
    plot_speed_vs_accident,
    plot_weather_vs_accidents,
)
from model_training import train_and_evaluate
from predictor import load_metadata, load_model, predict_risk
from preprocessing import clean_data, validate_user_input

st.set_page_config(page_title="SafeDrive Predictor", layout="wide")

@st.cache_data
def ensure_data_and_models():
    if not os.path.exists("data/train.csv") or not os.path.exists("data/test.csv"):
        generate_dataset()
    if not os.path.exists("models/metrics.json"):
        train_and_evaluate()

    train_df = pd.read_csv("data/train.csv")
    with open("models/metrics.json", "r", encoding="utf-8") as f:
        metrics = json.load(f)
    metadata = load_metadata()
    train_clean = clean_data(train_df, metadata["medians"])
    return train_df, train_clean, metrics, metadata

@st.cache_resource
def get_cached_model(model_file: str):
    return load_model(model_file)

train_raw, train_clean, metrics, metadata = ensure_data_and_models()

st.title("SafeDrive Predictor")
st.caption(
    "Educational Machine Learning app for estimating car accident risk based on synthetic driver data."
)

tab_predict, tab_eda, tab_models = st.tabs(
    ["Predict Risk", "Data Exploration", "Model Comparison"]
)

with tab_predict:
    st.subheader("Driver & Road Profile")
    selected_model_name = st.selectbox(
        "Select Machine Learning Model:",
        options=list(metrics.keys()),
        index=1,
    )

    col1, col2 = st.columns(2)
    with col1:
        varsta = st.number_input("Age (years)", min_value=18, max_value=100, value=25)
        experienta = st.number_input(
            "Driving Experience (years)", min_value=0, max_value=80, value=3
        )
        viteza = st.number_input(
            "Average Speed (km/h)", min_value=10.0, max_value=250.0, value=75.0, step=1.0
        )

    with col2:
        incidente = st.selectbox("Previous Incidents", options=[0, 1, 2, 3], index=0)
        vremea = st.selectbox(
            "Weather Condition", options=["Insorit", "Ploaie", "Zapada"], index=0
        )
        masina = st.selectbox("Car Type", options=["Sedan", "SUV", "Sport"], index=0)

    if st.button("Predict Accident Risk", type="primary"):
        errors = validate_user_input(int(varsta), int(experienta), float(viteza))
        if errors:
            for err in errors:
                st.error(err)
        else:
            model = get_cached_model(metrics[selected_model_name]["model_file"])
            user_data = {
                "Varsta": int(varsta),
                "Ani_Experienta": float(experienta),
                "Viteza_medie": float(viteza),
                "Conditii_Meteo": vremea,
                "Tip_Masina": masina,
                "Istoric_Incidente": int(incidente),
            }
            res = predict_risk(user_data, model, metadata["feature_columns"])

            st.divider()
            m1, m2 = st.columns(2)
            m1.metric("Safe Driving Probability", f"{res['prob_safe'] * 100:.2f}%")
            m2.metric("Accident Risk Probability", f"{res['prob_accident'] * 100:.2f}%")

            if res["prediction"] == 1:
                st.error("High Risk: This driver profile indicates an elevated accident risk.")
            else:
                st.success("Low Risk: This driver profile indicates safe driving conditions.")

            st.info(
                "Note: This prediction is based on simulated data and is intended for educational purposes only."
            )

with tab_eda:
    st.subheader("Dataset Overview (Training Set - 600 samples)")
    st.write("Missing values before cleaning:")
    st.dataframe(train_raw.isnull().sum().to_frame("Missing Values").T)

    st.write("Summary statistics (after median imputation):")
    st.dataframe(train_clean.describe().round(2))

    st.pyplot(plot_numeric_histograms(train_clean))

    c1, c2 = st.columns(2)
    with c1:
        st.pyplot(plot_weather_vs_accidents(train_clean))
        st.pyplot(plot_boxplots(train_clean))
    with c2:
        st.pyplot(plot_speed_vs_accident(train_clean))
        st.pyplot(plot_correlation_heatmap(train_clean))

with tab_models:
    st.subheader("Classifier Performance Comparison (Test Set - 200 samples)")
    summary_rows = []
    for name, m in metrics.items():
        summary_rows.append(
            {
                "Model": name,
                "Accuracy": m["accuracy"],
                "Precision": m["precision"],
                "Recall": m["recall"],
                "F1-Score": m["f1_score"],
                "ROC AUC": m["roc_auc"],
            }
        )
    st.dataframe(pd.DataFrame(summary_rows), use_container_width=True)

    inspect_model = st.selectbox(
        "Inspect Confusion Matrix & ROC Curve for:",
        options=list(metrics.keys()),
        key="inspect_model",
    )
    m = metrics[inspect_model]

    col_cm, col_roc = st.columns(2)
    with col_cm:
        fig_cm, ax_cm = plt.subplots(figsize=(5, 4))
        sns.heatmap(m["confusion_matrix"], annot=True, fmt="g",cmap="Reds", ax=ax_cm)
        ax_cm.set_title(f"Confusion Matrix - {inspect_model}")
        ax_cm.set_xlabel("Predicted")
        ax_cm.set_ylabel("Actual")
        st.pyplot(fig_cm)

    with col_roc:
        fig_roc, ax_roc = plt.subplots(figsize=(5, 4))
        ax_roc.plot(
            m["roc_curve"]["fpr"],
            m["roc_curve"]["tpr"],
            color="darkorange",
            lw=2,
            label=f"ROC (AUC = {m['roc_auc']:.2f})",
        )
        ax_roc.plot([0, 1], [0, 1], color="navy", lw=2, linestyle="--")
        ax_roc.set_xlabel("False Positive Rate")
        ax_roc.set_ylabel("True Positive Rate")
        ax_roc.set_title(f"ROC Curve - {inspect_model}")
        ax_roc.legend(loc="lower right")
        st.pyplot(fig_roc)
