import joblib
from fastapi import FastAPI
from fastapi.responses import FileResponse
import pandas as pd
import sqlite3

app = FastAPI()
model = joblib.load("model.pkl")

@app.get("/")
def home():
    return FileResponse("home.html")

@app.get("/form")
def form():
    return FileResponse("form.html")

@app.get("/predict")
def predict(bill_length: float, bill_depth: float, flipper: float, mass: float):
    penguin = pd.DataFrame([[bill_length, bill_depth, flipper, mass]], columns=model.feature_names_in_)
    prediction = str(model.predict(penguin)[0])
    save_prediction(bill_length, bill_depth, flipper, mass, prediction)
    return {"prediction": prediction}

@app.get("/history")
def history():
    with sqlite3.connect("predictions.db") as db:
        return db.execute("SELECT * FROM predictions").fetchall()

@app.get("/history-page")
def history_page():
    return FileResponse("history.html")

def create_table():
    with sqlite3.connect("predictions.db") as db:
        db.execute("""CREATE TABLE IF NOT EXISTS predictions (id INTEGER PRIMARY KEY, bill_length REAL, bill_depth REAL,
            flipper REAL, mass REAL, prediction TEXT, created_at TEXT DEFAULT (datetime('now', 'localtime')))""")
create_table()

def save_prediction(bill_length, bill_depth, flipper, mass, prediction):
    with sqlite3.connect("predictions.db") as db:
        db.execute("INSERT INTO predictions (bill_length, bill_depth, flipper, mass, prediction) VALUES (?, ?, ?, ?, ?)",
                   (bill_length, bill_depth, flipper, mass, prediction))