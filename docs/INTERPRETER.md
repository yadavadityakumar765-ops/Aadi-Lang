# Tree execution

Tree::eval visits a checked node directly. A recursive function gets a fresh Frame, while global variables live on Runtime. A Jump unwinds blocks for break, continue and return. Loops consume the first two and propagate returns to call.

Short circuiting skips the second child of false && expression. Assignment retains the array handle and index and checks the index again after evaluating the right side. This avoids holding an invalid vector reference across mutations.
