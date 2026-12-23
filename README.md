# 🃏 PokerLab – Texas Hold'em Equity Calculator

PokerLab is a Texas Hold'em poker equity calculator built using **C++, Node.js, and React**.

It calculates the probability of winning, tying, and overall equity for multiple players based on their hole cards and community cards.

## ✨ Features

- Supports **2–10 players**.
- Supports **0–5 community cards** (pre-flop, flop, turn, and river).
- Calculates:
  - Win Probability
  - Tie Probability
  - Equity Percentage
- **Quick Estimate:** Monte Carlo simulation using 100,000 trials.
- **Exact Calculation:** Evaluates all possible remaining board combinations.
- Interactive card selection interface.
- Live equity updates as cards are selected.
- Visual equity comparison using a pie chart.
- Duplicate card validation.

## 🛠️ Tech Stack

| Technology | Purpose |
|---|---|
| C++ | Poker hand evaluation and equity engine |
| Node.js | Backend API |
| Express.js | API server |
| React | Frontend interface |
| CSS | User interface styling |
| Vite | Frontend development server |

## 📁 Project Structure

```text
PokerLab/
├── src/
│   ├── main.cpp
│   └── card.cpp
├── include/
│   └── card.h
├── backend/
│   ├── server.js
│   └── package.json
├── frontend/
│   ├── src/
│   │   ├── App.jsx
│   │   └── App.css
│   └── package.json
├── .gitignore
└── README.md
```

## 🚀 Getting Started

### Prerequisites

Make sure you have installed:

- C++ compiler supporting C++17 (GCC recommended)
- Node.js and npm
- Git

### 1. Clone the repository

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
cd PokerHandAnalyser
```

### 2. Compile the C++ engine

Run this command from the project root:

```bash
g++ -std=c++17 -O2 -Iinclude src/main.cpp src/card.cpp -o poker.exe
```

### 3. Start the backend

Open a terminal:

```bash
cd backend
npm install
node server.js
```

The backend runs at:

`http://localhost:3000`

### 4. Start the frontend

Open another terminal from the project root:

```bash
cd frontend
npm install
npm run dev
```

Open the local URL displayed by Vite, usually:

`http://localhost:5173`

## 🧮 Calculation Methods

### Quick Estimate – Monte Carlo Simulation

Randomly simulates 100,000 possible board completions to estimate each player's winning probability and equity.

### Exact Calculation

Enumerates all possible remaining community card combinations to calculate the exact probabilities.

## 📊 Results

PokerLab displays:

- Win percentage
- Tie percentage
- Equity percentage

Equity accounts for the share of the pot a player can expect to receive, including split pots.

## 👨‍💻 Author

**Alok**

Built as a personal project to explore poker hand evaluation, probability, simulation, and full-stack development.
