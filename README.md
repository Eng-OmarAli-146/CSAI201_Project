# CSAI201 – University IT Support Management System

CSAI 201 – Phase 2. Deterministic time-driven simulation of a centralized university
IT support unit: ticket scheduling (NR / SR / UR), skill-based technician assignment,
cancellations, statistics and file input/output.

> 📖 **[TEAM_GUIDE.md](TEAM_GUIDE.md)** — دليل كامل بالعربي: توزيع الملفات على
> الفريق، شرح كل ملف، وشرح الكود كله للمذاكرة الذاتية.
> 📄 **[TEAM_GUIDE.pdf](TEAM_GUIDE.pdf)** — نفس الدليل كملف PDF جاهز للطباعة.

## Build

```bash
make
# or
g++ -std=c++11 -Wall -Wextra -pedantic -o itsupport \
    main.cpp Scheduler.cpp Ticket.cpp PriorityQueueUR.cpp CancelRequest.cpp
```

## Run

```bash
./itsupport
```

The program asks for:

1. Mode: `I` (interactive, shows the state every minute and waits for Enter) or `S` (silent).
2. Input file path.
3. Output file path (e.g. `result.txt`).

Both modes write identical output files.

## Input format

```
L                       number of locations
L location names        one token each
K                       number of problem codes
K rows: category duration   category is B or H, duration in minutes
ST_count GT_count       technician counts (IDs 1..ST are specialists, the rest general)
R                       number of request records
R rows: NR|SR QT RID LID PC   (UR adds a priority: UR QT RID LID PC PR)
C                       number of cancellation records
C rows: CT RID
```

Request records are sorted by QT, cancellation records by CT (equal times keep file order).

## Input validation

A bad file is rejected with a message starting with `Invalid input: ...`, followed by
`Failed to load input file: <path>` and exit code 1. No output file is written and
nothing is silently skipped:

- unknown request types (only `NR`, `SR`, `UR` are accepted)
- duplicate RIDs; non-positive RID, QT, CT or UR priority values
- request records not sorted by QT; cancellation records not sorted by CT
- problem categories other than `B` / `H`; non-positive service durations
- LID / PC outside `1..L` / `1..K`; wrong problem category for the request type
- negative location, problem-code, technician, request or cancellation counts
- incomplete (truncated) records anywhere in the file

## Output

- Completed tickets sorted by `FT` then `RID`, columns: `FT RID QT WT ST AT TID LID`
- Statistics: requests/completed/cancelled by type, locations, technicians,
  average waiting and resolution times, busy times, utilisation, location and category counts.

## Testing

- `sample_official.txt` – official sample from the requirements document
  (expected result is printed in that document).
- `sample_input.txt` – larger scenario: 36 requests, 7 cancellations.
- `testing/` – six comprehensive rubric test cases; each has `<name>.txt` (input) and
  `<name>_expected.txt` (expected output). See `testing/README.md`.
- `testing/invalid_*.txt` – 20 invalid inputs that must be rejected
  (exit code 1, clear `Invalid input:` message, no output file).
- `testing/edge_*.txt` – valid edge cases (no requests, no technicians)
  with expected output files.

```bash
printf 'S\ntesting/01_normal_fcfs.txt\nout.txt\n' | ./itsupport
diff out.txt testing/01_normal_fcfs_expected.txt && echo OK
```

Full automated check (all tests, both modes, official sample, validation, edge cases):

```bash
make && python3 testing/verify.py
```

Sanitizer build (AddressSanitizer + UndefinedBehaviorSanitizer):

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -fsanitize=address,undefined -g \
    -o /tmp/itsupport_asan \
    main.cpp Scheduler.cpp Ticket.cpp PriorityQueueUR.cpp CancelRequest.cpp
```
