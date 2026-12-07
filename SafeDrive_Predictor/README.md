# SafeDrive Predictor

**Repository Git:** https://gitlab.upb.ro/eliza_andreea.radu/safedrive_predictor
**Echipa (Grupa 325CC):** Radu Eliza-Andreea, Popescu Catalina

## Descrierea aplicatiei

**SafeDrive Predictor** este o aplicatie web interactiva de Machine Learning care estimeaza riscul de accident rutier pe baza profilului soferului (varsta, experienta, viteza medie, istoric incidente) si a conditiilor de drum (vreme, tipul masinii).

Aplicatia este structurata in trei sectiuni principale:
- **Predict Risk:** permite selectarea unui model antrenat, introducerea datelor unui sofer si afisarea probabilitatii de accident, alaturi de validarea input-ului.
- **Data Exploration (EDA):** prezinta valorile lipsa, statistici descriptive si grafice exploratorii (histograme, boxplot, violin plot, matrice de corelatie si distributia accidentelor pe conditii meteo).
- **Model Comparison:** compara 4 clasificatori (Logistic Regression Baseline, Logistic Regression Balanced, Random Forest Balanced, SVM Balanced)

*Nota: Setul de date este generat sintetic, iar aplicatia are scop exclusiv educational.*

## Limbaje si tehnologii folosite

- **Limbaj:** Python 3
- **Interfata web:** Streamlit
- **Machine Learning & preprocesare:** Scikit-Learn, Pandas, NumPy, Joblib
- **Vizualizare date:** Matplotlib, Seaborn
- **Testare automata:** Pytest

## Instructiuni de rulare si folosire

1. **Crearea si activarea mediului virtual (Linux / WSL):**

```bash
python3 -m venv .venv
source .venv/bin/activate
```

2. **Instalarea dependentelor:**

```bash
python -m pip install -r requirements.txt
```

3. **Generarea setului de date si antrenarea modelelor:**

```bash
python data_generator.py
python model_training.py
```

4. **Rularea testelor unitare:**

```bash
pytest
```

5. **Pornirea aplicatiei web:**

```bash
streamlit run app.py
```

Dupa pornire, aplicatia se deschide in browser la adresa locala afisata in terminal (implicit `http://localhost:8501`).

## Contributii individuale

- **Radu Eliza-Andreea:**
    - generarea setului de date sintetic si impartirea stratificata train/test (`data_generator.py`);
    - pipeline-ul de preprocesare, imputarea valorilor lipsa, one-hot encoding si validarea inputului (`preprocessing.py`);
    - antrenarea, evaluarea si salvarea modelelor si a metricilor (`model_training.py`);
    - configurarea testelor unitare (`test_app.py`) si a mediului de executie (`requirements.txt`).

- **Popescu Catalina:**
    - implementarea graficelor de analiza exploratorie a datelor (`eda.py`);
    - modulul de incarcare a modelelor si calcul al predictiilor (`predictor.py`);
    - dezvoltarea interfetei web interactive in Streamlit cu cele 3 tab-uri (`app.py`);
    - verificarea fluxului end-to-end si redactarea documentatiei (`README.md`).

## Dificultati intampinate si solutii

1. **Dezechilibrul claselor in setul de date:**
    - *Problema:* Modelul baseline de Logistic Regression avea recall scazut pe clasa minoritara (accidente).
    - *Solutie:* Am folosit impartire stratificata (`stratify=df["Accident"]`) si am introdus modele cu `class_weight="balanced"`, evaluand performanta prin Recall, F1-Score si ROC AUC, nu doar Accuracy.

2. **Prevenirea data leakage-ului si alinierea coloanelor la predictie:**
    - *Problema:* Calcularea medianelor pe tot setul de date sau aplicarea `pd.get_dummies` pe un singur profil de utilizator ducea la scurgeri de informatii sau la coloane lipsa la inferenta.
    - *Solutie:* Am calculat medianele exclusiv pe `train.csv`, le-am salvat impreuna cu lista exacta de coloane in `models/preprocessing_metadata.joblib`, iar la predictie reindexam input-ul pe aceleasi coloane (`fill_value=0`).

3. **Configurarea mediului Python pe WSL / Ubuntu (PEP 668):**
    - *Problema:* Instalarea directa cu `pip` a returnat eroarea `externally-managed-environment`, iar instalarea pachetelor pe partitia Windows (`/mnt/c`) a fost foarte lenta.
    - *Solutie:* Am izolat dependentele intr-un mediu virtual dedicat (`venv`) si am rulat instalarea prin `python -m pip install -r requirements.txt`.
