# Fixed-Income Risk Analytics

A C++ command-line tool that prices a small fixed-coupon bond portfolio and estimates interest-rate sensitivity under +/-100 basis point yield shocks.

## Objective

Price fixed-coupon bonds, calculate duration measures, and estimate portfolio sensitivity to interest-rate changes.

## Features

- Reads bond portfolio data from a CSV file
- Calculates bond price using discounted cash flows
- Calculates Macaulay duration
- Calculates modified duration
- Estimates portfolio value under a 100 basis point rate increase
- Estimates portfolio value under a 100 basis point rate decrease
- Exports bond-level analytics to a CSV file

## Files

- `data/bonds.csv` — sample bond portfolio input file
- `src/main.cpp` — C++ source code
- `outputs/bond_analytics.csv` — exported bond-level analytics
- `.gitignore` — excludes compiled binary files

## Sample Output

Current portfolio value: $197,410.08  
Value if rates rise 100 bps: $187,775.28  
Change if rates rise 100 bps: -$9,634.81  
Value if rates fall 100 bps: $207,821.53  
Change if rates fall 100 bps: $10,411.45  

## Tools

- C++
- CSV input/output
- Git/GitHub