# Fish Market Auction Ledger Phase 3

A menu-driven C++ console program for recording fish market auctions. It demonstrates an abstract `Participant` base class, `Seller` and `Buyer` subclasses, virtual functions, overloaded operators, and fixed-size binary record storage.

## Build and run

Compile with a C++11 or newer compiler:

```sh
g++ -std=c++11 auction_ledger.cpp -o auction_ledger
./auction_ledger
```

The program reads and writes `auctions.dat` in its current working directory. It supports up to 100 in-memory records per run.

## Menu

1. Create an auction
2. Display all auctions
3. Search by auction ID
4. Update quantity or highest bid
5. Delete an auction
6. Show the auction summary
7. Exit

The binary file uses the compiler's native structure layout and is intended for use with a compatible build.
