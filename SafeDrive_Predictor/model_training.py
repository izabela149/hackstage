import json
import os
import joblib
import pandas as pd
from sklearn.ensemble import RandomForestClassifier
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import (
    accuracy_score,
    confusion_matrix,
    f1_score,
    precision_score,
    recall_score,
    roc_auc_score,
    roc_curve,
)
from sklearn.pipeline import Pipeline
from sklearn.preprocessing import StandardScaler
from sklearn.svm import SVC

from preprocessing import prepare_train_test

def train_and_evaluate(
    data_dir: str = "data", models_dir: str = "models"
) -> dict:
    train_df = pd.read_csv(os.path.join(data_dir, "train.csv"))
    test_df = pd.read_csv(os.path.join(data_dir, "test.csv"))

    X_train, X_test, y_train, y_test, medians, feature_columns = prepare_train_test(
        train_df, test_df
    )

    models = {
        "Logistic Regression (Baseline)": LogisticRegression(max_iter=2000),
        "Logistic Regression (Balanced)": LogisticRegression(
            max_iter=2000, class_weight="balanced"
        ),
        "Random Forest (Balanced)": RandomForestClassifier(
            n_estimators=200, random_state=42, class_weight="balanced"
        ),
        "SVM (Balanced)": Pipeline(
            [
                ("scaler", StandardScaler()),
                (
                    "svm",
                    SVC(
                        kernel="rbf",
                        probability=True,
                        class_weight="balanced",
                        random_state=42,
                    ),
                ),
            ]
        ),
    }

    os.makedirs(models_dir, exist_ok=True)
    metadata = {
        "medians": medians,
        "feature_columns": feature_columns,
    }
    joblib.dump(metadata, os.path.join(models_dir, "preprocessing_metadata.joblib"))

    results = {}

    for name, model in models.items():
        model.fit(X_train, y_train)
        y_pred = model.predict(X_test)
        y_proba = model.predict_proba(X_test)[:, 1]

        fpr, tpr, _ = roc_curve(y_test, y_proba)
        cm = confusion_matrix(y_test, y_pred)

        file_slug = (
            name.lower().replace(" ", "_").replace("(", "").replace(")", "")
            + ".joblib"
        )
        model_path = os.path.join(models_dir, file_slug)
        joblib.dump(model, model_path)

        results[name] = {
            "model_file": file_slug,
            "accuracy": round(float(accuracy_score(y_test, y_pred)), 4),
            "precision": round(
                float(precision_score(y_test, y_pred, zero_division=0)), 4
            ),
            "recall": round(float(recall_score(y_test, y_pred, zero_division=0)), 4),
            "f1_score": round(float(f1_score(y_test, y_pred, zero_division=0)), 4),
            "roc_auc": round(float(roc_auc_score(y_test, y_proba)), 4),
            "confusion_matrix": cm.tolist(),
            "roc_curve": {"fpr": fpr.tolist(), "tpr": tpr.tolist()},
        }

        print(
            f"{name}: Acc={results[name]['accuracy']}, "
            f"Prec={results[name]['precision']}, "
            f"Rec={results[name]['recall']}, "
            f"F1={results[name]['f1_score']}"
        )

    metrics_path = os.path.join(models_dir, "metrics.json")
    with open(metrics_path, "w", encoding="utf-8") as f:
        json.dump(results, f, indent=2)

    print(f"Metricile au fost salvate in {metrics_path}")
    return results

if __name__ == "__main__":
    train_and_evaluate()
