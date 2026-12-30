<div align="center">

# Chelo 1.0.1 & CheloM 1.0.1 (UCI Chess Engines)

### **Original C++20 NNUE Chess Engines — ~2600 CCRL Blitz in 3 MB**

Built from scratch by **Prasanna** to power [**Chelo (`chelo.in`)**](https://chelo.in/), an offline-first living chess companion. Standalone Windows and Linux UCI binaries with bundled NNUE models for desktop chess GUIs and rating-list testing.

<h2><a href="https://github.com/PrasannaOne/Chelo-UCI/releases/tag/v1.0.1">⬇ Download UCI Binaries (v1.0.1)</a></h2>

[**Play at chelo.in**](https://chelo.in/) · [**Google Play**](https://play.google.com/store/apps/details?id=dev.prasannaone.chelo) · [**CheloFlips**](https://chelo.in/flips/) · [**Benchmarks**](https://chelo.in/benchmarks) · [**Discord**](https://discord.gg/JCm6Jc2TnZ) · [**License**](LICENSE) · [**Built by Prasanna ↗**](https://prasannaone.github.io/)

<br>

<img src="docs/screenshots/chelo-banner.jpg" alt="Chelo — Living Chess Companion & UCI Engine" width="760" />

</div>

---

## Download UCI Engines (Desktop GUIs & CCRL)

Standalone **Windows (`x86_64`)** and **Linux (`x86_64`, glibc 2.35+)** UCI releases for **Fastchess**, **Cutechess**, **Arena**, **BanksiaGUI**, **Lucas Chess**, and **CCRL / CEGT** testing are published under [**Releases → `v1.0.1`**](https://github.com/PrasannaOne/Chelo-UCI/releases/tag/v1.0.1).

| Engine | NNUE Model | Estimated Strength | Intended Role |
| :--- | :--- | :--- | :--- |
| **`Chelo 1.0.1`** (`Chelo-1.0.1-win64.zip` / `linux-x64.zip`) | **3.00 MB** (`dual-nnue-gm-kb8.bin`, King-Bucket NNUE) | **~2590–2650 CCRL Blitz** | Flagship engine for desktop GUIs, offline Game Review, and rating lists |
| **`CheloM 1.0.1`** (`CheloM-1.0.1-win64.zip` / `linux-x64.zip`) | **394 KB** (`dual-nnue-v38-256.bin`, Compact NNUE) | **~2250–2320 CCRL Blitz** | Ultra-compact engine also compiled to WebAssembly (`chelo.wasm`) for smooth offline play on any phone |

**Model files:** Keep the release's `models/` folder beside the executable. Lookup is strictly executable-relative (independent of the GUI's working directory): `chelo` / `chelo.exe` loads the 3.00 MB King-Bucket model; `cheloM` / `cheloM.exe` loads the 394 KB compact model, plus the optional `kpk-wdl.bin` bitbase. If the required NNUE file is missing, truncated, or invalid, the engine exits cleanly with an error instead of silently running without NNUE. Run `--verify` or check the `uci` handshake to inspect the loaded model size and path.

---

## Origin, Architecture & Verification

* **Original Engine:** Written from scratch in C++20. Native desktop binaries and browser WebAssembly builds share the same move generator, search, and NNUE evaluation core.
* **NNUE Evaluation:** External quantized NNUE weights (`models/`) with incremental accumulator updates and optional KPK WDL bitbase support.
* **Search & Pruning:** Iterative-deepening negamax alpha-beta search with quiescence search, transposition table, move ordering, and complete FIDE draw handling (threefold/fivefold repetition, 50/75-move rule, and insufficient material).
* **Supported UCI Options:** `Hash` (1–256 MB), `Threads` (single-threaded), `Move Overhead`, `Bond_LoRA`, `Arena_LoRA`, and `Clear Hash`.
* **Perft Verification:** Move generator verified node-exact in CI:
  * **Startpos:** depth 1 = `20`, depth 2 = `400`, depth 3 = `8,902`, depth 4 = `197,281`
  * **Kiwipete:** depth 1 = `48`, depth 2 = `2,039`, depth 3 = `97,862`
  * **Positions 3–6:** verified node-exact in automated tests

---

## Verified `v1.0.1` CCRL-Anchor Gauntlets (1,000 Games)

> **Unhandicapped Fastchess STC Gauntlet** (`10+0.1s`, 1 thread, 16 MB hash; Toga II 128 MB hash, colour-swapped pairs).
> **Stability:** **0 crashes, 0 timeouts, 0 illegal moves** across all 1,000 games.
> *Clean* scores exclude games forfeited by opponent binary crashes; *Raw* scores include all 200 scheduled games.

| Matchup | Clean Score (Crash-Excluded) | Clean Elo Diff | Raw 200-Game Score (95% CI) | Raw Report |
| :--- | :--- | :--- | :--- | :--- |
| **Chelo 1.0.1** (3.00 MB) vs **Fruit 2.1** (~2700) | **72W · 102L · 18D** (42.2%, 192g) | **−54.7** | 44.5% (−38.4 ± 48.2) | [report-chelo-vs-fruit.txt](benchmarks/results/report-chelo-vs-fruit.txt) |
| **Chelo 1.0.1** (3.00 MB) vs **GNU Chess 6.2.7** (~2661) | **64W · 102L · 18D** (39.7%, 184g) | **−72.8** | 44.5% (−38.4 ± 44.5) | [report-chelo-vs-gnuchess.txt](benchmarks/results/report-chelo-vs-gnuchess.txt) |
| **Chelo 1.0.1** (3.00 MB) vs **Toga II** (~2800+, 128 MB) | **30W · 136L · 26D** (22.4%, 192g) | **−215.9** | 25.5% (−186.3 ± 56.1) | [report-chelo-vs-toga2.txt](benchmarks/results/report-chelo-vs-toga2.txt) |
| **Chelo 1.0.1** (3.00 MB) vs **CheloM 1.0.1** (394 KB) | **173W · 19L · 8D** (88.5%, 200g) | **+354.5** | 88.5% (+354.5 ± 71.0) | [report-chelo-vs-chelom.txt](benchmarks/results/report-chelo-vs-chelom.txt) |
| **CheloM 1.0.1** (394 KB) vs **GNU Chess 6.2.7** (~2661) | **21W · 165L · 4D** (12.1%, 190g) | **−344.4** | 16.5% (−281.7 ± 71.2) | [report-chelom-vs-gnuchess.txt](benchmarks/results/report-chelom-vs-gnuchess.txt) |

<details>
<summary><strong>Historical v1.0 Baseline (200-Game Paired Stockfish UCI_Elo Runs)</strong></summary>

| Engine | Model Size | Opponent (200 paired games, 100 ms/move) | Score | Elo Diff (95% CI) | Raw Report |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Chelo 1.0** | 3.00 MB | Stockfish `UCI_Elo 2500` | 107W · 75L · 18D (58.0%) | +56.1 (+7.3 to +104.9) | [report-gmkb8-vs-sf2500.txt](benchmarks/results/report-gmkb8-vs-sf2500.txt) |
| **Chelo 1.0** | 3.00 MB | Stockfish `UCI_Elo 2400` | 131W · 51L · 18D (70.0%) | +147.2 (+94.7 to +199.7) | [report-gmkb8-vs-sf2400.txt](benchmarks/results/report-gmkb8-vs-sf2400.txt) |
| **CheloM 1.0** | 394 KB | Stockfish `UCI_Elo 2100` | 111W · 66L · 23D (61.3%) | +79.5 (+30.1 to +129.0) | [report-v38-vs-sf2100.txt](benchmarks/results/report-v38-vs-sf2100.txt) |
| **Chelo 1.0** | 3.00 MB | **CheloM 1.0** (394 KB) | 176W · 14L · 10D (90.5%) | +391.6 (+309.5 to +473.7) | [report-gmkb8-vs-v38.txt](benchmarks/results/report-gmkb8-vs-v38.txt) |

</details>

---

## About Chelo (`chelo.in`)

`Chelo 1.0.1` and `CheloM 1.0.1` power [**Chelo**](https://chelo.in/) — an ad-free, offline-first chess companion for web and Android engineered to run smoothly on any device, including budget 4 GB RAM phones. Start at beginner strength and grow together across adaptive sparring, offline Game Review with plain-language coaching in 75 languages, personalized Blunder Drills, puzzles, openings, Live WebRTC PvP, and playable community chess worlds on [**CheloFlips**](https://chelo.in/flips/).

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
* **Creator:** [Prasanna](https://prasannaone.github.io/) · [support@chelo.in](mailto:support@chelo.in) · Legal & DMCA: [legal@chelo.in](mailto:legal@chelo.in)
* **Terms & Privacy:** [Terms of Service](https://chelo.in/terms) · [Privacy Policy](https://chelo.in/privacy)
