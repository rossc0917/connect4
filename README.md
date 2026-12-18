# -- Personal Project: Connect 4 AI --

By __Chayton Ross__

This is a project using a minimax algorithm to determine optimal turn decisions for an AI opponent in Connect 4.
The goal is to add different levels of difficulty, as well as a potential capability to learn and improve its skills. 

Recent developments have included fixing bugs in minimax algorithm, adding a sliding context window that evaluates scores more closely at each stage, and a focus on pruning faster by starting from the most important columns (center, then work outwards). Best-case, we are reducing the minimax algorithm complexity from O(b^d) (previously, nothing was pruned) to O(b^(d/2)). 

A benchmark was developed to simulate and compare performance across both models, and ran a simulation of 100 games (each X and O 50 times). Here are the current results:

=== Simulation Results (100 games in 94s) ===
New Model Wins: 95 (95%) [As X: 45, As O: 50]
Old Model Wins: 5 (5%)
Draws:          0 (0%)
