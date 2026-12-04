<div align="center">

# Chelo 1.0 & CheloM 1.0 (UCI Chess Engines)

### **Original C++20 NNUE Chess Engines — Self-Contained Windows & Linux UCI Binaries**

Built from scratch by solo developer **Prasanna** to power [**Chelo (`chelo.in`)**](https://chelo.in/), an offline-first living chess companion. Both engines ship as self-contained UCI executables with embedded NNUE weights (no external `.bin` file required).

<h2><a href="https://github.com/PrasannaOne/Chelo-UCI/releases/tag/v1.0">⬇ Download UCI Binaries (v1.0)</a></h2>

[**Play Live at chelo.in**](https://chelo.in/) · [**Mirror**](https://chelo.pages.dev/) · [**Benchmarks**](https://chelo.in/benchmarks.html) · [**License**](LICENSE) · [**Built by Prasanna ↗**](https://prasannaone.github.io/)

<br>

<img src="docs/screenshots/chelo-banner.jpg" alt="Chelo — Living Chess Companion & UCI Engine" width="760" />

</div>

---

## Download UCI Engines (Desktop GUIs & CCRL)

Standalone **Windows (`x86_64`)** and **Linux (`x86_64`)** UCI binaries for **CuteChess**, **Arena**, **BanksiaGUI**, **Lucas Chess**, and **CCRL / CEGT** testing are published under [**Releases → `v1.0`**](https://github.com/PrasannaOne/Chelo-UCI/releases/tag/v1.0):

| Binary | Embedded NNUE | Intended Role |
| :--- | :--- | :--- |
| **`Chelo 1.0`** (`Chelo-1.0-win64.zip` / `linux-x64.zip`) | **3.00 MB** (King-Bucket NNUE) | Flagship standalone UCI engine for desktop GUIs & rating lists |
| **`CheloM 1.0`** (`CheloM-1.0-win64.zip` / `linux-x64.zip`) | **394 KB** (Compact NNUE) | Ultra-compact engine also compiled to WebAssembly (`chelo.wasm`) for instant offline mobile/browser play |

---

## Origin, Architecture & Verification

* **Original Engine:** Written from scratch in C++20 (not a Stockfish or third-party engine derivative). Native C++20 and browser WebAssembly builds share bit-identical move generation and search logic.
* **Self-Contained NNUE:** Neural weights are compiled directly into each binary—just register the executable in any UCI GUI and play.
* **Search & Pruning:** Negamax alpha-beta search up to **depth 32** with quiescence search, transposition table, move ordering, and full FIDE draw handling (threefold/fivefold repetition, 50/75-move rule, insufficient material).
* **Supported UCI Options:** `Hash`, `Threads`, `UCI_LimitStrength`, `UCI_Elo`, `Move Overhead`.
* **Perft Verification:** Move generator verified against standard perft suites:
  * **Startpos:** depth 1 = `20`, depth 2 = `400`, depth 3 = `8,902`, depth 4 = `197,281`
  * **Kiwipete:** depth 1 = `48`, depth 2 = `2,039`, depth 3 = `97,862`
  * **Positions 3–6:** verified node-exact in automated CI

---

## Paired UCI Gauntlet Benchmarks

> **200-Game Colour-Swapped Paired Gauntlets** (100 opening pairs, 100 ms/move, single core, GitHub Actions `ubuntu-latest`).
> *Note: `UCI_Elo`-limited Stockfish gauntlets are provided as reproducible baseline tests rather than formal CCRL pool ratings—testers are encouraged to run the published binaries directly in their own gauntlets and rating pools.*

| Engine | Model Size | Opponent (200 paired games, 100 ms/move) | Score | Elo Diff (95% CI) | Raw Report |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Chelo 1.0** | **3.00 MB** | Stockfish `UCI_Elo 2500` | **107W · 75L · 18D (58.0%)** | **+56.1** (+7.3 to +104.9) | [report-gmkb8-vs-sf2500.txt](benchmarks/results/report-gmkb8-vs-sf2500.txt) |
| **Chelo 1.0** | **3.00 MB** | Stockfish `UCI_Elo 2400` | **131W · 51L · 18D (70.0%)** | **+147.2** (+94.7 to +199.7) | [report-gmkb8-vs-sf2400.txt](benchmarks/results/report-gmkb8-vs-sf2400.txt) |
| **CheloM 1.0** | **394 KB** | Stockfish `UCI_Elo 2100` | **111W · 66L · 23D (61.3%)** | **+79.5** (+30.1 to +129.0) | [report-v38-vs-sf2100.txt](benchmarks/results/report-v38-vs-sf2100.txt) |
| **Chelo 1.0** | **3.00 MB** | **CheloM 1.0** (394 KB) | **176W · 14L · 10D (90.5%)** | **+391.6** (+309.5 to +473.7) | [report-gmkb8-vs-v38.txt](benchmarks/results/report-gmkb8-vs-v38.txt) |

> *Transparency note:* An earlier 200-game baseline of Chelo 1.0 vs. Stockfish `UCI_Elo 2500` scored 62.5% (+88.7 Elo, 95% CI +39.0 to +138.5); both runs sit within overlapping 95% confidence intervals.


---

## About the Chelo Companion App (`chelo.in`)

`Chelo 1.0` and `CheloM 1.0` were built to power [**Chelo**](https://chelo.in/)—a zero-ad, offline-first chess companion PWA & Android app (~5 MB total with offline engine, 18,000 puzzles, and 2,439 openings) that starts at 200 Elo and grows with you across sparring, offline Game Review, Puzzles, Study Lab, and Live WebRTC PvP.

<div align="center">
<img src="docs/screenshots/chelo-screenshots.jpg" alt="Chelo App Screenshots — Main Board, Companion Personality, Offline Review, 18,000 Puzzles, 2,439 Openings, and Settings" width="820" />
</div>

---

## License & Contact

* **UCI Engine License:** Freeware for personal play, GUI analysis, rating-list testing (CCRL / CEGT / SPCC / TCEC), and non-commercial redistribution of unmodified release archives. See [`LICENSE`](LICENSE) for full terms.
* **Play Online / Mobile:** [chelo.in](https://chelo.in/) (mirror: [chelo.pages.dev](https://chelo.pages.dev/))
* **Creator:** [Prasanna](https://prasannaone.github.io/) · `PrasannaOneRV@gmail.com`
* **Terms & Privacy:** [Terms of Service](https://chelo.in/terms.html) · [Privacy Policy](https://chelo.in/privacy.html)
