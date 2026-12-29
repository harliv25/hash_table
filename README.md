# Hash Table in C

A simple, beginner-friendly implementation of a **Hash Table** in C, built while learning data structures and memory management

## What It Does

This program lets you store, update, and look up key-value string pairs (like `"name" -> "Rohan"` or `"city" -> "Mumbai"`) using a fixed-size hash table (`53` buckets).

### Features
* **Heap-allocated items & table** using `malloc`, `calloc`, and `strdup`
* **Polynomial rolling hash function** with a prime base (`151`) larger than the ASCII alphabet (`128`) to spread keys evenly
* **Collision handling** using linear probing (if a slot is taken, check the next slot and wrap around)
* **Safe memory cleanup** freeing items inside-out (`key` -> `value` -> `item` -> `items` array -> `table`)

## How to Compile and Run

Since `get_hash()` uses `pow()` from `<math.h>`, link the math library with `-lm`:

```bash
gcc hasht.c -o hasht -lm
./hasht
```

### Expected Output

```text
Rohan
Mumbai
C
not found
```

## File Structure

* `hasht.c` — Complete single-file implementation with beginner-friendly inline comments

## How It Works (Quick Overview)

1. **`item` struct**: Stores a single `key` and `val` pair (heap-copied strings via `strdup`).
2. **`table` struct**: Holds `size` (`53`), current `count`, and `items` (a pointer to an array of `item*` pointers initialized to `NULL` with `calloc`).
3. **`get_hash(s, a, m)`**: Converts a string key into an index between `0` and `m - 1`.
4. **`insert(t, k, v)`**: Hashes the key, updates the value if the key already exists, or probes forward to the next empty slot on collision.
5. **`search(t, k)`**: Looks up a key and returns its value, or `NULL` if not found.
6. **`del_table(t)`**: Frees all allocated memory cleanly before the program exits.

## Limitations & Next Steps

* Fixed capacity of `53` items (no dynamic resizing yet)
* No `delete` function for individual keys yet (tombstone handling)
* Can be split into modular files (`hash_table.h`, `hash_table.c`, `main.c`)
