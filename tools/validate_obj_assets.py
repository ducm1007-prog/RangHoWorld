#!/usr/bin/env python3
"""Validate authored OBJ/MTL source assets before importing them into Unreal."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
ASSETS = [
    Path("Content/Art/Buildings/SaigonTubeHouse_A.obj"),
    Path("Content/Art/Buildings/CholonShophouse_B.obj"),
    Path("Content/Art/Buildings/SaigonOfficeTower_A.obj"),
    Path("Content/Art/Foliage/SaigonStreetTree_A.obj"),
]

def validate_obj(relative_path: Path) -> list[str]:
    path = ROOT / relative_path
    errors: list[str] = []
    if not path.is_file():
        return [f"{relative_path}: file missing"]
    vertex_count = 0
    face_count = 0
    used_materials: set[str] = set()
    libraries: list[str] = []
    max_index = 0
    for line_number, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        parts = line.split()
        if parts[0] == "v":
            if len(parts) < 4:
                errors.append(f"{relative_path}:{line_number}: malformed vertex")
            else:
                try:
                    tuple(float(value) for value in parts[1:4])
                    vertex_count += 1
                except ValueError:
                    errors.append(f"{relative_path}:{line_number}: non-numeric vertex")
        elif parts[0] == "mtllib" and len(parts) >= 2:
            libraries.extend(parts[1:])
        elif parts[0] == "usemtl" and len(parts) == 2:
            used_materials.add(parts[1])
        elif parts[0] == "f":
            face_count += 1
            if len(parts) < 4:
                errors.append(f"{relative_path}:{line_number}: face has fewer than 3 vertices")
                continue
            for token in parts[1:]:
                try:
                    index = int(token.split("/")[0])
                except ValueError:
                    errors.append(f"{relative_path}:{line_number}: invalid face index {token}")
                    continue
                if index <= 0:
                    errors.append(f"{relative_path}:{line_number}: only positive OBJ indices are supported")
                max_index = max(max_index, index)
    if vertex_count == 0 or face_count == 0:
        errors.append(f"{relative_path}: no usable vertices/faces")
    if max_index > vertex_count:
        errors.append(f"{relative_path}: face index {max_index} exceeds {vertex_count} vertices")
    if not libraries:
        errors.append(f"{relative_path}: no mtllib declaration")
    declared_materials: set[str] = set()
    for library in libraries:
        mtl_path = path.parent / library
        if not mtl_path.is_file():
            errors.append(f"{relative_path}: material library missing: {mtl_path}")
            continue
        for raw in mtl_path.read_text(encoding="utf-8").splitlines():
            parts = raw.strip().split()
            if len(parts) == 2 and parts[0] == "newmtl":
                declared_materials.add(parts[1])
    missing = sorted(used_materials - declared_materials)
    if missing:
        errors.append(f"{relative_path}: undefined materials: {', '.join(missing)}")
    print(f"{relative_path}: {vertex_count} vertices, {face_count} faces, "
          f"{len(used_materials)} material slots")
    return errors

def main() -> int:
    errors = []
    for asset in ASSETS:
        errors.extend(validate_obj(asset))
    if errors:
        print("\n".join(f"ERROR: {error}" for error in errors), file=sys.stderr)
        return 1
    print("All authored OBJ/MTL source assets passed structural validation.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
