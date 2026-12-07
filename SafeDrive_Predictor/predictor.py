import os
import joblib
import pandas as pd

from preprocessing import encode_features

def load_metadata(models_dir: str = "models") -> dict:
    return joblib.load(os.path.join(models_dir, "preprocessing_metadata.joblib"))

def load_model(model_file: str, models_dir: str = "models"):
    return joblib.load(os.path.join(models_dir, model_file))

def predict_risk(
    user_input: dict, model, feature_columns: list[str]
) -> dict:
    input_df = pd.DataFrame([user_input])
    input_encoded = encode_features(input_df, expected_columns=feature_columns)

    proba = model.predict_proba(input_encoded)[0]
    pred = int(model.predict(input_encoded)[0])

    return {
        "prediction": pred,
        "prob_safe": float(proba[0]),
        "prob_accident": float(proba[1]),
    }
