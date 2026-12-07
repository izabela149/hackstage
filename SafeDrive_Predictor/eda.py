import matplotlib.pyplot as plt
import seaborn as sns
import pandas as pd

def plot_numeric_histograms(df: pd.DataFrame):
    cols = ["Varsta", "Ani_Experienta", "Viteza_medie", "Istoric_Incidente"]
    fig, axes = plt.subplots(2, 2, figsize=(10, 7))
    for ax, col in zip(axes.flatten(), cols):
        ax.hist(df[col].dropna(), bins=15, color="salmon", edgecolor="black", alpha=0.8)
        ax.set_title(col)
        ax.set_xlabel(col)
        ax.set_ylabel("Count")
    fig.suptitle("Distribution of Numeric Features", fontsize=14)
    fig.tight_layout()
    return fig

def plot_weather_vs_accidents(df: pd.DataFrame):
    fig, ax = plt.subplots(figsize=(7, 4))
    sns.countplot(data=df, x="Conditii_Meteo", hue="Accident", palette="Set1", ax=ax)
    ax.set_title("Accidents by Weather Condition")
    ax.set_xlabel("Weather")
    ax.set_ylabel("Number of Drivers")
    fig.tight_layout()
    return fig

def plot_boxplots(df: pd.DataFrame):
    fig, ax = plt.subplots(figsize=(7, 4))
    sns.boxplot(data=df[["Varsta", "Viteza_medie"]], ax=ax)
    ax.set_title("Boxplot for Outlier Detection")
    fig.tight_layout()
    return fig

def plot_correlation_heatmap(df: pd.DataFrame):
    numeric_cols = [
        "Varsta",
        "Ani_Experienta",
        "Viteza_medie",
        "Istoric_Incidente",
        "Accident",
    ]
    fig, ax = plt.subplots(figsize=(7,5))
    sns.heatmap(
        df[numeric_cols].corr(), annot=True, cmap="RdBu", vmin=-1, vmax=1, ax=ax
    )
    ax.set_title("Correlation Matrix")
    fig.tight_layout()
    return fig

def plot_speed_vs_accident(df: pd.DataFrame):
    fig, ax = plt.subplots(figsize=(6, 4))
    sns.violinplot(
        data=df, x="Accident", y="Viteza_medie", hue="Accident", legend=False, ax=ax
    )
    ax.set_title("Average Speed vs Accident Outcome")
    ax.set_xlabel("Accident (0 = No, 1 = Yes)")
    ax.set_ylabel("Average Speed (km/h)")
    fig.tight_layout()
    return fig
