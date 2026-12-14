"""Check the bundled film and source assets, or a newly encoded movie."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]


def source_check():
    for row in (ROOT / "SHA256SUMS").read_text(encoding="utf-8").splitlines():
        expected, name = row.split("  ", 1)
        path = (ROOT / name).resolve()
        if ROOT not in path.parents or hashlib.sha256(path.read_bytes()).hexdigest() != expected:
            raise ValueError(f"Checksum mismatch: {name}")
        print(f"OK  {name}")


def movie_check(movie):
    metadata = json.loads(subprocess.check_output([
        "ffprobe", "-v", "error", "-show_streams", "-count_frames",
        "-show_format", "-of", "json", str(movie),
    ]))
    v, a = metadata["streams"]
    if (v["codec_name"], v["width"], v["height"], v["pix_fmt"]) != ("h264", 1920, 1080, "yuv420p"):
        raise ValueError("Unexpected video format")
    if v["avg_frame_rate"] != "60/1" or v["r_frame_rate"] != "60/1" or int(v["nb_read_frames"]) != 300:
        raise ValueError("Expected 300 frames at 60 fps")
    if any(v[k] != "bt709" for k in ("color_space", "color_primaries", "color_transfer")):
        raise ValueError("Missing BT.709 colour tags")
    if (a["codec_name"], int(a["channels"]), int(a["sample_rate"])) != ("aac", 2, 48000):
        raise ValueError("Unexpected audio format")
    if any(abs(float(track["duration"]) - 5.0) > 0.0005 for track in (v, a, metadata["format"])):
        raise ValueError("Expected exactly five seconds of both video and audio")
    subprocess.run(["ffmpeg", "-v", "error", "-xerror", "-nostdin", "-i", str(movie),
                    "-f", "null", "-"], check=True)
    print(f"OK  {movie.name}: 1920 x 1080, 300 frames, 60 fps, 5.000 s, stereo 48 kHz")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("movie", type=Path, nargs="?", help="Optional new MP4 to check instead of the original")
    args = parser.parse_args()
    if args.movie is None:
        source_check()
    movie_check(args.movie or ROOT / "film" / "SummerChime.mp4")
