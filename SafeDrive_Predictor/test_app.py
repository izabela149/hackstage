import pandas as pd
import numpy as np
from preprocessing import clean_data, compute_medians, validate_user_input

def test_validate_user_input_valid():
    assert validate_user_input(30, 5, 70.0) == []

def test_validate_user_input_invalid_experience():
    errors = validate_user_input(20, 5, 70.0)
    assert len(errors) == 1

def test_clean_data_fills_missing():
    df = pd.DataFrame(
        {
            "Viteza_medie": [50.0, np.nan, 70.0],
            "Ani_Experienta": [2.0, 4.0, np.nan],
        }
    )
    medians = compute_medians(df)
    cleaned = clean_data(df, medians)
    assert cleaned.isnull().sum().sum() == 0
