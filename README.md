# Multi-Vehicle Parking Lot Management System (C++17)

A fully working, tested C++ implementation of the classic parking-lot LLD
(Low-Level Design) 

## Build & Run

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make

./parking_lot_demo      # run the demo
./tests/run_tests       # run all 12 unit/integration tests
```

No external dependencies — the test harness (`tests/MiniTest.h`) is a
tiny header-only framework, so the whole thing builds with just CMake +
g++/clang, no network fetch of GoogleTest required. Swap it for
GoogleTest/Catch2 trivially if your CI pipeline already has it.

## Architecture

```
Vehicle (abstract)              ParkingSpot (abstract)
 ├── Bike                        ├── CompactSpot
 ├── Car                         ├── LargeSpot
 └── Truck                       └── HandicappedSpot

FeeStrategy (abstract)          ParkingObserver (abstract)
 ├── HourlyFeeStrategy           └── DisplayBoard
 └── FlatFeeStrategy

ParkingTicket        ParkingLot (Singleton, owns everything above)
```

## OOP concepts mapped to code

| Concept | Where |
|---|---|
| Abstraction | `Vehicle`, `ParkingSpot`, `FeeStrategy`, `ParkingObserver` are pure virtual interfaces |
| Inheritance | `Bike/Car/Truck` from `Vehicle`; `CompactSpot/LargeSpot/HandicappedSpot` from `ParkingSpot` |
| Polymorphism | `findAvailableSpot()` calls `canFitVehicle()` through a base pointer — resolved via vtable at runtime, no `if/else` on type |
| Encapsulation | `ParkingSpot::occupied_` is private; only `park()`/`unpark()` can mutate it, and they enforce invariants |
| RAII | `ParkingLot` takes `std::unique_ptr<Vehicle>` ownership on park, releases it back to the caller on unpark; spots are `std::unique_ptr<ParkingSpot>` owned by the lot |
| Singleton | `ParkingLot::getInstance()` — Meyers' singleton, thread-safe by C++11 static-init guarantee |
| Strategy | `FeeStrategy` — swap `HourlyFeeStrategy` for `FlatFeeStrategy` at runtime with zero changes to `ParkingLot` |
| Observer | `ParkingObserver`/`DisplayBoard` — `ParkingLot` broadcasts availability changes without knowing who's listening |
| Exception safety | Custom exception hierarchy (`ParkingLotFullException`, `InvalidTicketException`) instead of error codes or silent nullptr returns |

## Talking points for the interview (be ready to defend these)

**"Why abstract class instead of a plain enum + switch?"**
Because every time you add a vehicle/spot type, a switch-based design
forces you to touch every function that switches on it. The abstract
class puts the type-specific behavior next to the type itself
(Open/Closed Principle) — `findAvailableSpot()` never needs to change
when a new spot type is added.

**"Why Singleton for ParkingLot — what breaks without it?"**
A physical lot is one shared resource with one source of truth for spot
availability. Two independent instances in the same process could each
believe the same physical spot is free and double-issue a ticket for it.
The trade-off: Singletons make unit testing harder (global mutable
state — see how the tests in `ParkingLotTests.cpp` have to be careful
about shared state across test cases) and don't extend to *multiple*
lots in one process.

**"How would you extend this to multiple lots across a city?"**
Refactor `ParkingLot` from a Singleton into a plain class, and introduce
a `ParkingLotManager` (itself a Singleton, or just a registry) that owns
a `std::vector<std::unique_ptr<ParkingLot>>` or `map<LotId, ParkingLot>`.
Client code goes through the manager to pick a lot (e.g. nearest lot
with availability) before calling `parkVehicle`. This is a good signal
you know when to *stop* over-engineering: don't add the manager until
you actually need multiple lots.

**"How would you add a promo/weekend rate without breaking existing code?"**
Add a new `FeeStrategy` subclass (e.g. `WeekendFlatDiscountStrategy`) and
inject it via `setFeeStrategy()`. Nothing in `ParkingLot` or
`ParkingTicket` changes — that's the point of the Strategy pattern.

**"What happens if two threads park at the same time?"**
`ParkingLot` guards all shared state with a single `std::mutex`. It's a
coarse-grained lock (whole-lot lock per operation), which is correct but
not maximally concurrent — a natural follow-up is per-floor or
per-spot locking if profiling showed contention.

## Project layout

```
include/            all headers (public interfaces)
src/                implementations + main.cpp demo driver
tests/              MiniTest.h harness + 12 unit/integration tests
CMakeLists.txt      top-level build (static lib + demo + tests)
tests/CMakeLists.txt
```
