"""
Login to the LVA telemetry API using your OLCF credentials and save a token file.
The token lasts 8 hours. You may need to pip install "requests" first.
"""
# Later we should add a login screen to UE.
import requests, getpass, argparse
from pathlib import Path
from dotenv import load_dotenv
import os

# Load environment variables from .env file
load_dotenv()

BASE_URL = os.getenv("BASE_URL")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(
        description = __doc__.strip(),
        allow_abbrev = False,
        formatter_class = argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument("--dest", type = Path, default = "./.api-token")
    parser.add_argument("--user")
    args = parser.parse_args()

    user = args.user
    if not user:
        user = input('USERNAME: ')
    password = getpass.getpass("PASSCODE: ")

    response = requests.post(f'{BASE_URL}/token', data = {
        "username": user, 'password': password,
    })

    if not response.ok:
        print(response.json().get('message', response.text))
    else:
        token = response.json()['access_token']
        args.dest.parent.mkdir(exist_ok = True, parents = True)
        args.dest.write_text(token)
        print(f"Success! Token saved to {args.dest}")
