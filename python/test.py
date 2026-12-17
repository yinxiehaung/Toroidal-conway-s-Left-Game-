import time

INIT = [
    "#...##.####.#",
    "#.##......###",
    "#####.......#",
    "##...##..##..",
    ".#....##....#",
    "..###..#..###",
    "##..#....##.#",
    ".#####..###..",
]
H, W = len(INIT), len(INIT[0])
DELAY = 0.05    # 每步間隔（秒）
STEPS = 280


def step(g, torus):
    new = [[0] * W for _ in range(H)]
    for r in range(H):
        for c in range(W):
            n = 0
            for dr in (-1, 0, 1):
                for dc in (-1, 0, 1):
                    if dr == 0 and dc == 0:
                        continue
                    y, x = r + dr, c + dc
                    if torus:
                        y, x = y % H, x % W
                    elif not (0 <= y < H and 0 <= x < W):
                        continue
                    n += g[y][x]
            new[r][c] = int(n == 3 or (n == 2 and g[r][c] == 1))
    return new


def show(k, t, f):
    diff = sum(t[r][c] != f[r][c] for r in range(H) for c in range(W))
    print("\033[H\033[J", end="")    # 清除畫面
    print(f"Step {k}    不同格數: {diff}")
    print(f"{'Torus':<{W}}    Flat")
    for a, b in zip(t, f):
        left = "".join("#" if v else "." for v in a)
        right = "".join("#" if v else "." for v in b)
        print(f"{left}    {right}")


def main():
    t = f = [[int(ch == "#") for ch in row] for row in INIT]
    merged = None
    for k in range(STEPS + 1):
        show(k, t, f)
        if merged is None and t == f and k > 0:
            merged = k
            time.sleep(2)            # 重合瞬間停一下
        time.sleep(DELAY)
        t, f = step(t, True), step(f, False)
    print(f"第一次重合: 第 {merged} 步")


if __name__ == "__main__":
    main()
