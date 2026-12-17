# Tokens and spans

In parser.hpp, lex advances through the source by byte. It recognizes comments before division and two-character operators before single characters. Each Token records its kind, spelling, offset, line and column. The CLI supplies the file name. Columns are one-based byte positions.

Run `aadi tokens examples/calculator.aadi`. The first token is the identifier print at offset zero. EOF has zero width. Unterminated quotes and comments are lexical errors. The scan runs in linear time for a fixed operator table.
