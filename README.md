# Parking Lot Management System (C++17)

This is my implementation of the classic parking-lot design problem you
see in almost every SDE low-level design round (Amazon, Uber, Ola,
Flipkart all ask some version of this). I built it to actually practice
defending OOP design decisions out loud, not just to get something
compiling.

## How to build and run it

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
mingw32-make

./parking_lot_demo      # runs the demo
./tests/run_tests       # runs all 12 unit/integration tests
```

No external test framework needed — `tests/MiniTest.h` is a small
header-only harness I wrote so the whole project builds with just CMake
and g++, without pulling in GoogleTest over the network. If you've got
GoogleTest/Catch2 already set up in your CI, swapping it in wouldn't
take much.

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

## Where each OOP concept actually shows up

| Concept | Where |
|---|---|
| Abstraction | `Vehicle`, `ParkingSpot`, `FeeStrategy`, `ParkingObserver` are all pure virtual interfaces |
| Inheritance | `Bike/Car/Truck` extend `Vehicle`; `CompactSpot/LargeSpot/HandicappedSpot` extend `ParkingSpot` |
| Polymorphism | `findAvailableSpot()` calls `canFitVehicle()` through a base class pointer — resolved at runtime via the vtable, no type-checking `if/else` chain anywhere |
| Encapsulation | `ParkingSpot::occupied_` is private; the only way to change it is through `park()`/`unpark()`, which enforce the invariants themselves |
| RAII | `ParkingLot` takes ownership of a `std::unique_ptr<Vehicle>` when it's parked and hands it back on unpark; spots are owned the same way |
| Singleton | `ParkingLot::getInstance()` — Meyers' singleton, so it's thread-safe without extra locking for the init itself |
| Strategy | `FeeStrategy` — you can swap `HourlyFeeStrategy` for `FlatFeeStrategy` at runtime without touching `ParkingLot` at all |
| Observer | `ParkingObserver`/`DisplayBoard` — the lot broadcasts availability changes without caring who's actually listening |
| Exceptions | Custom hierarchy (`ParkingLotFullException`, `InvalidTicketException`) instead of error codes or returning nullptr and hoping the caller checks |

## Questions I'd expect in an interview about this (and how I'd answer them)

**Why an abstract class instead of just an enum + switch statement?**
Because every time you add a new vehicle or spot type with a switch-based
design, you end up touching every function that switches on it. Putting
the behavior on the class itself means `findAvailableSpot()` never has
to change when a new spot type gets added — that's the whole point of
the Open/Closed Principle.

**Why is ParkingLot a Singleton — what actually breaks if it isn't?**
A real parking lot is one physical resource with one source of truth for
what's free. If you had two independent instances in the same process,
they could each think the same spot is empty and hand out two tickets
for it. The honest trade-off here is that Singletons make testing
annoying (global state — you can see this in `ParkingLotTests.cpp`,
where the tests have to be careful not to step on each other), and it
doesn't scale to *multiple* lots in one process without more work.

**How would you extend this to handle multiple lots across a city?**
I'd pull `ParkingLot` out of being a Singleton and add a
`ParkingLotManager` on top that owns a collection of lots
(`vector<unique_ptr<ParkingLot>>` or similar). Callers would go through
the manager to pick a lot — say, the nearest one with space — before
calling `parkVehicle`. I'd only add this once it's actually needed
though; building it upfront would be over-engineering for a problem that
doesn't exist yet.

**How would you add something like a weekend discount without breaking
existing code?**
Just add a new `FeeStrategy` subclass and inject it through
`setFeeStrategy()`. Nothing in `ParkingLot` or `ParkingTicket` needs to
change — that's exactly what the Strategy pattern buys you.

**What happens if two threads try to park at the same time?**
Everything shared is behind one `std::mutex`, so it's correct but
coarse-grained — the whole lot locks per operation. If this were under
real load and profiling showed contention, the next step would be
locking per floor or per spot instead of the whole lot.

## Project layout

```
include/            headers (the public interfaces)
src/                actual implementations + main.cpp demo
tests/              MiniTest.h harness + 12 tests
CMakeLists.txt      top-level build config
tests/CMakeLists.txt
```