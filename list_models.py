import requests
import json

API_KEY = "AIzaSyDo02lMDf6HMAKRaCwzdeLcSnHRWlLB_jo"
URL = f"https://generativelanguage.googleapis.com/v1beta/models?key={API_KEY}"

try:
    response = requests.get(URL)
    response.raise_for_status()
    models = response.json()
    print("Available Models:")
    for model in models.get('models', []):
        print(f"- {model['name']}")
        if 'supportedGenerationMethods' in model:
             print(f"  Methods: {model['supportedGenerationMethods']}")

except Exception as e:
    print(f"Error: {e}")
    if hasattr(e, 'response') and e.response is not None:
        print(e.response.text)
