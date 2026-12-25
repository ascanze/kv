# kv

A small persistent key-value store written in C, built to learn the language.

## Features
- `set`, `get` and `delete` commands
- Data is saved to `data.txt` on `quit` and loaded at startup

## Build and run
```
gcc -Wall -Wextra -g kv.c -o kv
./kv
```

## Example
```
> set name Bob
key = name, value = Bob
> get name
getting name
Value: Bob
> quit
```

## Limitations
- Keys and values can't contain spaces
- Holds up to 100 entries
- Changes are lost if the program closes without `quit`

## Next steps
- Replace linear search with a hash table
- Add tests and a Makefile