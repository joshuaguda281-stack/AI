import argparse
from pathlib import Path

try:
    import face_recognition
except ModuleNotFoundError as exc:
    raise SystemExit(
        "face_recognition is not installed for this Python interpreter.\n"
        "Activate the project virtual environment, then run:\n"
        "  python -m pip install face_recognition"
    ) from exc


parser = argparse.ArgumentParser(description="Find faces in an image.")
parser.add_argument(
    "image",
    nargs="?",
    default="group_photo.jpg",
    help="Path to the image (default: group_photo.jpg)",
)
args = parser.parse_args()

image_path = Path(args.image).expanduser()
if not image_path.is_file():
    raise SystemExit(f"Image file not found: {image_path}")

group_image = face_recognition.load_image_file(str(image_path))
face_locations = face_recognition.face_locations(group_image)
print(f"Found {len(face_locations)} face(s) in {image_path}.")