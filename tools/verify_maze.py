#!/usr/bin/env python3
"""Check connectivity and relative steering on the actual Pebble-Man board."""
from collections import deque
from pathlib import Path
import re


def read_maze():
    source = Path(__file__).resolve().parents[1] / "src/c/games/pebbleman.c"
    text = source.read_text(encoding="utf-8")
    rows = int(re.search(r"#define MR (\d+)", text)[1])
    cols = int(re.search(r"#define MC (\d+)", text)[1])
    board = text.split("MAZE[MR] = {", 1)[1].split("};", 1)[0]
    maze = re.findall(r'"([#.oPG -]+)"', board)
    if len(maze) != rows or any(len(row) != cols for row in maze):
        raise ValueError(f"Expected a {cols} by {rows} maze")
    return maze


def check(maze):
    cells = {(r, c) for r, row in enumerate(maze)
             for c, ch in enumerate(row) if ch != "#"}
    (start,) = [(r, c) for r, c in cells if maze[r][c] == "P"]
    seen = {start}
    queue = deque([start])
    ok = True
    while queue:
        r, c = queue.popleft()
        exits = {(r+1, c), (r-1, c), (r, c+1), (r, c-1)} & cells
        # Both buttons turn 90 degrees. A stopped player cannot reverse.
        if len(exits) < 2:
            print(f"Dead end at row {r}, column {c}")
            ok = False
        queue.extend(exits - seen)
        seen.update(exits)
    if cells - seen:
        print(f"Unreachable cells: {sorted(cells - seen)}")
        ok = False
    return ok


if __name__ == "__main__":
    if not check(read_maze()):
        raise SystemExit(1)
    print("All open cells are reachable and have at least two exits.")
