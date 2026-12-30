<div align="center">

# Chelo 1.0 & CheloM 1.0 (UCI Chess Engines)

### **Original C++20 NNUE Chess Engines — Windows & Linux UCI Releases**

Built from scratch by solo developer **Prasanna** to power [**Chelo (`chelo.in`)**](https://chelo.in/), an offline-first living chess companion. The release includes the UCI executables and their NNUE model files for desktop chess GUIs and rating-list testing.

<h2><a href="https://github.com/PrasannaOne/Chelo-UCI/releases/tag/v1.0">⬇ Download UCI Binaries (v1.0)</a></h2>

[**Play at chelo.in**](https://chelo.in/) · [**Google Play**](https://play.google.com/store/apps/details?id=dev.prasannaone.chelo) · [**CheloFlips**](https://chelo.in/flips/) · [**Benchmarks**](https://chelo.in/benchmarks) · [**Discord**](https://discord.gg/JCm6Jc2TnZ) · [**License**](LICENSE) · [**Built by Prasanna ↗**](https://prasannaone.github.io/)

<br>

<img src="docs/screenshots/chelo-banner.jpg" alt="Chelo — Living Chess Companion & UCI Engine" width="760" />

</div>

---

## Download UCI Engines (Desktop GUIs & CCRL)

Standalone **Windows (`x86_64`)** and **Linux (`x86_64`)** UCI releases for **CuteChess**, **Arena**, **BanksiaGUI**, **Lucas Chess**, and **CCRL / CEGT** testing are published under [**Releases → `v1.0`**](https://github.com/PrasannaOne/Chelo-UCI/releases/tag/v1.0).

| Engine | NNUE Model | Intended Role |
| :--- | :--- | :--- |
| **`Chelo 1.0`** (`Chelo-1.0-win64.zip` / `linux-x64.zip`) | **3.00 MB** (`dual-nnue-gm-kb8.bin`, King-Bucket NNUE) | Flagship engine for desktop GUIs and rating lists |
| **`CheloM 1.0`** (`CheloM-1.0-win64.zip` / `linux-x64.zip`) | **394 KB** (`dual-nnue-v38-256.bin`, Compact NNUE) | Compact engine also compiled to WebAssembly (`chelo.wasm`) for offline mobile/browser play |

**Model files:** Keep the release's `models/` directory beside the engine executable. Model lookup is relative to the executable's actual location, not the GUI's working directory. `chelo` / `chelo.exe` loads the 3.00 MB King-Bucket model; `cheloM` / `cheloM.exe` loads the 394 KB compact model. The optional `kpk-wdl.bin` is loaded from the same directory. If the required NNUE file is missing, truncated, the wrong size, or has an invalid header, the engine exits with an error instead of silently running without NNUE. The UCI handshake reports the loaded model size and path.

---

## Origin, Architecture & Verification

* **Original Engine:** Written from scratch in C++20, not a Stockfish or third-party engine derivative. Native C++20 and browser WebAssembly builds share the engine's move-generation and search implementation.
* **NNUE Evaluation:** Uses the supplied external NNUE model files in `models/`. The release includes the 3.00 MB King-Bucket model and the 394 KB compact model; the engine can also use the optional KPK WDL bitbase.
* **Search & Pruning:** Iterative-deepening negamax alpha-beta search with quiescence search, transposition table, move ordering, and full FIDE draw handling (threefold/fivefold repetition, 50/75-move rule, and insufficient material).
* **Supported UCI Options:** `Hash` (1–256 MB), `Threads` (single-threaded), `Move Overhead`, `Bond_LoRA`, `Arena_LoRA`, and `Clear Hash`.
* **Perft Verification:** Move generator verified against standard perft suites:
  * **Startpos:** depth 1 = `20`, depth 2 = `400`, depth 3 = `8,902`, depth 4 = `197,281`
  * **Kiwipete:** depth 1 = `48`, depth 2 = `2,039`, depth 3 = `97,862`
  * **Positions 3–6:** verified node-exact in automated CI

---

## Paired UCI Gauntlet Benchmarks

> **200-Game Colour-Swapped Paired Gauntlets** (100 opening pairs, 100 ms/move, single core, GitHub Actions `ubuntu-latest`).
> *Note: Stockfish opponents are tested with `UCI_Elo` limits as reproducible baseline comparisons, not as formal CCRL pool ratings. Testers are encouraged to run the published releases directly in their own gauntlets and rating pools.*

| Engine | Model Size | Opponent (200 paired games, 100 ms/move) | Score | Elo Diff (95% CI) | Raw Report |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Chelo 1.0** | **3.00 MB** | Stockfish `UCI_Elo 2500` | **107W · 75L · 18D (58.0%)** | **+56.1** (+7.3 to +104.9) | [report-gmkb8-vs-sf2500.txt](benchmarks/results/report-gmkb8-vs-sf2500.txt) |
| **Chelo 1.0** | **3.00 MB** | Stockfish `UCI_Elo 2400` | **131W · 51L · 18D (70.0%)** | **+147.2** (+94.7 to +199.7) | [report-gmkb8-vs-sf2400.txt](benchmarks/results/report-gmkb8-vs-sf2400.txt) |
| **CheloM 1.0** | **394 KB** | Stockfish `UCI_Elo 2100` | **111W · 66L · 23D (61.3%)** | **+79.5** (+30.1 to +129.0) | [report-v38-vs-sf2100.txt](benchmarks/results/report-v38-vs-sf2100.txt) |
| **Chelo 1.0** | **3.00 MB** | **CheloM 1.0** (394 KB) | **176W · 14L · 10D (90.5%)** | **+391.6** (+309.5 to +473.7) | [report-gmkb8-vs-v38.txt](benchmarks/results/report-gmkb8-vs-v38.txt) |

> *Transparency note:* An earlier 200-game baseline of Chelo 1.0 vs. Stockfish `UCI_Elo 2500` scored 62.5% (+88.7 Elo, 95% CI +39.0 to +138.5); both runs sit within overlapping 95% confidence intervals.

---

## About the Chelo Companion App (`chelo.in`)

`Chelo 1.0` and `CheloM 1.0` power [**Chelo**](https://chelo.in/) — an ad-free, offline-first chess companion for web and Android that starts at beginner strength and grows with you across sparring, offline Game Review, puzzles, openings, Study Lab, Live WebRTC PvP, and community visual/audio mod packs on [**CheloFlips**](https://chelo.in/flips/).

* **Web App:** [chelo.in](https://chelo.in/) · [Explore](https://chelo.in/explore) · [Game Review](https://chelo.in/review) · [CheloFlips](https://chelo.in/flips/)
* **Android:** [Google Play](https://play.google.com/store/apps/details?id=dev.prasannaone.chelo)
* **Community & Modding:** [Discord](https://discord.gg/JCm6Jc2TnZ) · [Mod Pack Spec](https://chelo.in/pack.md)

<div align="center">
<img src="docs/screenshots/chelo-screenshots.jpg" alt="Chelo App Screenshots — Main Board, Companion Personality, Offline Review, Puzzles, Openings, and Settings" width="820" />
</div>

---

## License & Contact

* **UCI Engine License:** Freeware for personal play, GUI analysis, rating-list testing (CCRL / CEGT / SPCC / TCEC), and non-commercial redistribution of unmodified release archives. See [`LICENSE`](LICENSE) for full terms.
* **Play Online / Mobile:** [chelo.in](https://chelo.in/) · [Google Play](https://play.google.com/store/apps/details?id=dev.prasannaone.chelo)
* **Community & Support:** [Discord](https://discord.gg/JCm6Jc2TnZ) · [Ko-fi](https://ko-fi.com/PrasannaOne)
* **Creator:** [Prasanna](https://prasannaone.github.io/) · [support@chelo.in](mailto:support@chelo.in)
* **Terms & Privacy:** [Terms of Service](https://chelo.in/terms) · [Privacy Policy](https://chelo.in/privacy)
