import requests
import base64
import sys
import json
import os

# API Key provided by user
API_KEY = "AIzaSyDo02lMDf6HMAKRaCwzdeLcSnHRWlLB_jo"
URL = f"https://generativelanguage.googleapis.com/v1beta/models/gemini-2.0-flash:generateContent?key={API_KEY}"

def detect_bottle(image_path):
    if not os.path.exists(image_path):
        print(f"Error: File {image_path} not found.")
        return

    print(f"Reading image: {image_path}")
    with open(image_path, "rb") as image_file:
        image_data = base64.b64encode(image_file.read()).decode("utf-8")

    # Construct the JSON payload
    payload = {
        "contents": [{
            "parts": [
                {"text": "Is there a plastic bottle in this image? Answer only with '1' for yes or '0' for no. Do not provide any other text."},
                {
                    "inline_data": {
                        "mime_type": "image/jpeg",
                        "data": image_data
                    }
                }
            ]
        }]
    }

    headers = {
        "Content-Type": "application/json"
    }

    print("Sending request to Gemini API...")
    try:
        response = requests.post(URL, headers=headers, data=json.dumps(payload))
        response.raise_for_status()
        
        result = response.json()
        # print(json.dumps(result, indent=2)) # Debug: print full response
        
        try:
            answer = result["candidates"][0]["content"]["parts"][0]["text"].strip()
            print(f"API Response: {answer}")
            if answer == "1":
                print("Result: BOTTLE DETECTED")
            elif answer == "0":
                print("Result: NO BOTTLE")
            else:
                print(f"Unexpected response: {answer}")
        except (KeyError, IndexError) as e:
            print("Error parsing response structure.")
            print(result)

    except requests.exceptions.RequestException as e:
        print(f"API Request failed: {e}")
        if hasattr(e, 'response') and e.response is not None:
            print(e.response.text)

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python test_api.py <path_to_image.jpg>")
    else:
        detect_bottle(sys.argv[1])
