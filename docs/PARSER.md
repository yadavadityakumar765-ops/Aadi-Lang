# Precedence climbing

Parser::program reads functions and statements. stmt selects by leading keyword. expr consumes a primary or unary expression, then extends it with indexing, postfix updates and binary operators.

For `a+b*c`, the recursive right operand of + accepts * because its precedence is higher. For `a=b=c`, equal precedence is allowed on the right. All other binary groups raise the minimum by one. Guard bounds recursive nesting. File parsing synchronizes at statement boundaries or declarations and reports up to 20 syntax errors. The REPL discards the failed submission.
