from datetime import datetime, timezone
from fastapi import FastAPI
from pydantic import BaseModel, Field
import json

app = FastAPI(title="Evidence-Aware Agricultural IoT Ingestion Gateway")

class SensorPayload(BaseModel):
    farm_id: str
    village_code: int
    soil_ph: float = Field(..., ge=3.5, le=10.5)
    soil_moisture: int = Field(..., ge=0, le=100)
    source: str = "simulated_iot"

@app.post("/ingest/iot")
def ingest_sensor_reading(payload: SensorPayload):
    record = payload.model_dump()
    record["provenance"] = "simulated_iot"
    record["train_eligible"] = False  # Prevents synthetic telemetry from contaminating empirical training
    record["ingested_at_utc"] = datetime.now(timezone.utc).isoformat()
    with open("iot_evidence_log.jsonl", "a") as f:
        f.write(json.dumps(record) + "\n")
    return {"status": "accepted", "provenance": record["provenance"], "train_eligible": False}
