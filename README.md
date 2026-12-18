# Connect 4 AI

**By Chayton Ross**

An experimental Connect 4 AI built around the **Minimax algorithm**, designed to make strategic decisions and compete against human players or other AI models.

The long-term goal is to introduce multiple difficulty levels and potentially develop a learning capability that allows the AI to improve its gameplay over time.

---

## Current Development

Recent improvements have focused on making the Minimax algorithm both more effective and more efficient:

- **Algorithm Improvements:** Fixed bugs in the Minimax implementation to improve decision-making accuracy.
- **Sliding Evaluation Window:** Introduced a sliding context window to evaluate board positions more precisely at each stage of the game.
- **Move Ordering:** Prioritized the center columns, working outward, to explore strategically important moves first and improve pruning efficiency.
- **Performance Benchmarking:** Developed a simulation framework to compare the performance of the updated AI against the previous implementation.

### Algorithm Optimization

The original implementation explored the game tree without pruning, resulting in a worst-case time complexity of:

`O(b^d)`

With improved pruning and move ordering, the goal is to approach:

`O(b^(d/2))`

This represents the theoretical best-case improvement associated with effective alpha-beta pruning, rather than a guaranteed complexity for every game.

---

## Performance Benchmark

A benchmark consisting of **100 simulated games** was conducted, with each model playing as both X and O in 50 games.

### Simulation Results

| Metric | New Model | Old Model |
|:---|---:|---:|
| Wins | **95** | 5 |
| Win Rate | **95%** | 5% |

<details>
<summary><strong>New Model: Win Breakdown</strong></summary>

- As X: 45 wins
- As O: 50 wins

</details>

| Additional Metric | Result |
|:---|---:|
| Total Games | 100 |
| Draws | 0 |
| Simulation Time | 94 seconds |

### Key Takeaway

The updated model won **95 out of 100 games**, a substantial improvement over the previous implementation. These results demonstrate the effectiveness of the recent algorithmic improvements in head-to-head simulations.

---

Relevant Works Moving Forward
https://arxiv.org/abs/2405.16595
