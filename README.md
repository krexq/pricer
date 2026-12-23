# Option pricer

Prices European call and put options in C++ with a binomial tree, and checks the result against the Black-Scholes formula.

## How it works

The tree splits the option's life into `n` steps. At each step the stock moves up or down, and the size of the move comes from the volatility and the length of the step.

At the end of the tree, the option's payoff is known for every possible stock price. The program then works backwards: each earlier value is the average of the two values after it, weighted by the risk-neutral probability and discounted by one step of interest.

Black-Scholes is the exact price the tree approaches as the steps get smaller, so it shows whether the tree is correct.

## How to run

```
g++ -std=c++17 main.cpp -o main
./main
```

The program asks for these inputs, in this order:

| Input | Meaning | Example |
|---|---|---|
| type | 1 for a call, 0 for a put | 1 |
| start | stock price today | 100 |
| strike | strike price | 100 |
| n | number of steps | 1000 |
| sigma | yearly volatility, as a decimal | 0.2 |
| T | time to expiry, in years | 1 |
| r | yearly risk-free interest rate, as a decimal | 0.05 |

Output for this example:

```
Binomial tree price: 10.4486
Black-Scholes call price: 10.4506
```

## Results

Same inputs as above, with a different number of steps:

| Steps | Tree | Black-Scholes | Difference |
|---|---|---|---|
| 1 | 12.1623 | 10.4506 | 1.7117 |
| 10 | 10.2534 | 10.4506 | 0.1972 |
| 100 | 10.4306 | 10.4506 | 0.0200 |
| 1000 | 10.4486 | 10.4506 | 0.0020 |

In this example, 10 times more steps make the error about 10 times smaller.

## Limits and next steps

- European options only, with no dividends
- Volatility and interest rate stay constant

Next: American options, Monte Carlo pricing, the Greeks and implied volatility.