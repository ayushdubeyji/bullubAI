import json

with open(r"C:\Users\dell\.gemini\antigravity\brain\78f8e11f-ee52-4462-a311-eadd57944bfe\.system_generated\logs\transcript_full.jsonl", "r", encoding="utf-8") as f:
    for line in f:
        if '"step_index":67' in line:
            print(json.loads(line)["content"])
