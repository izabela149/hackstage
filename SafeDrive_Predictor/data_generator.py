import os
import numpy as np
import pandas as pd
from sklearn.model_selection import train_test_split

def generate_dataset(n_samples: int = 800, seed: int = 42, output_dir: str = "data"):
    np.random.seed(seed)

    id_sofer = [f"SOF_{i}" for i in range(1, n_samples + 1)]
    varsta = np.random.randint(18, 75, n_samples)
    ani_experienta = np.maximum(0, varsta - 18 - np.random.randint(0, 5, n_samples).astype(float))

    viteza_medie = np.random.normal(60, 15, n_samples)
    viteza_medie = np.clip(viteza_medie, 30, 140).round(1)

    vremea = np.random.choice(
        ["Insorit", "Ploaie", "Zapada"], n_samples, p=[0.6, 0.3, 0.1]
    )
    tip_masina = np.random.choice(
        ["Sedan", "SUV", "Sport"], n_samples, p=[0.5, 0.4, 0.1]
    )
    istoric_incidente = np.random.choice(
        [0, 1, 2, 3], n_samples, p=[0.6, 0.25, 0.1, 0.05]
    )

    viteza_medie[np.random.choice(n_samples, 40, replace=False)] = np.nan
    ani_experienta[np.random.choice(n_samples, 30, replace=False)] = np.nan

    risc = (
        (np.nan_to_num(viteza_medie, nan=60) / 140 * 0.4)
        - (np.nan_to_num(ani_experienta, nan=5) / 50 * 0.3)
        + (istoric_incidente / 3 * 0.2)
    )
    risc += np.where(vremea == "Zapada", 0.15, 0)
    risc += np.where(vremea == "Ploaie", 0.05, 0)

    accident = (risc > 0.35).astype(int)

    df = pd.DataFrame(
        {
            "ID_Sofer": id_sofer,
            "Varsta": varsta,
            "Ani_Experienta": ani_experienta,
            "Viteza_medie": viteza_medie,
            "Conditii_Meteo": vremea,
            "Tip_Masina": tip_masina,
            "Istoric_Incidente": istoric_incidente,
            "Accident": accident,
        }
    )

    train_df, test_df = train_test_split(
        df, test_size=200, random_state=seed, stratify=df["Accident"]
    )

    os.makedirs(output_dir, exist_ok=True)
    train_path = os.path.join(output_dir, "train.csv")
    test_path = os.path.join(output_dir, "test.csv")

    train_df.to_csv(train_path, index=False)
    test_df.to_csv(test_path,index=False)

    print(f"Salvat {len(train_df)} randuri in {train_path}")
    print(f"Salvat {len(test_df)} randuri in {test_path}")
    return train_df, test_df

if __name__ == "__main__":
    generate_dataset()
