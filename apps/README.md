# Two apps built with Aadi 0.3.0

From the repository root, use the development compiler on PATH. Create an empty directory named data first. Only grant access to a dedicated directory you trust.

## Reading journal

```sh
aadi run apps/journal/main.aadi --data-dir data
```

Enter add, then a book title and a note on separate lines. Use list, find or quit. The app appends JSON records to journal.jsonl. Searches match title and note, ignoring ASCII case. Invalid records are reported and skipped.

## Word frequency report

Put up to 32 KiB of plain text in data/input.txt. The app recognizes runs of ASCII letters and digits, groups case variants together and prints the most frequent word. Ties use alphabetical order. The app replaces data/counts.csv with a sorted word and count table.

```sh
aadi run apps/words/main.aadi --data-dir data
```

Both apps also support --engine=ast. To run a saved copy, compile the main file with -o app.aadiBC and use aadi exec app.aadiBC --data-dir data.
