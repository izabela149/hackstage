import pandas as pd

def compute_medians(train_df: pd.DataFrame) -> dict:
    return {
        "Viteza_medie": float(train_df["Viteza_medie"].median()),
        "Ani_Experienta": float(train_df["Ani_Experienta"].median()),
    }

def clean_data(df: pd.DataFrame, medians: dict) -> pd.DataFrame:
    df_clean = df.copy()
    df_clean["Viteza_medie"] = df_clean["Viteza_medie"].fillna(medians["Viteza_medie"])
    df_clean["Ani_Experienta"] = df_clean["Ani_Experienta"].fillna(
        medians["Ani_Experienta"]
    )
    return df_clean

def encode_features(
    df: pd.DataFrame, expected_columns: list[str] | None = None
) -> pd.DataFrame:
    cols_to_drop = [c for c in ["ID_Sofer", "Accident"] if c in df.columns]
    features = df.drop(columns=cols_to_drop)
    encoded = pd.get_dummies(features, drop_first=True)

    if expected_columns is not None:
        encoded = encoded.reindex(columns=expected_columns, fill_value=0)

    return encoded

def prepare_train_test(train_df: pd.DataFrame, test_df: pd.DataFrame):
    medians = compute_medians(train_df)
    train_clean = clean_data(train_df, medians)
    test_clean = clean_data(test_df, medians)

    X_train = encode_features(train_clean)
    y_train = train_clean["Accident"]

    feature_columns = list(X_train.columns)
    X_test = encode_features(test_clean, expected_columns=feature_columns)
    y_test = test_clean["Accident"]

    return X_train, X_test, y_train, y_test, medians, feature_columns

def validate_user_input(varsta: int, experienta: int, viteza: float) -> list[str]:
    errors = []
    if varsta < 18 or varsta > 100:
        errors.append("Age must be between 18 and 100.")
    if experienta < 0:
        errors.append("Driving experience cannot be negative.")
    if experienta > varsta - 18:
        errors.append(
            f"Driving experience ({experienta} yrs) cannot exceed maximum possible years for age {varsta} ({varsta - 18} yrs)."
        )
    if viteza < 10 or viteza > 250:
        errors.append("Average speed must be between 10 and 250 km/h.")
    return errors
