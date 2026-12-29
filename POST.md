# Can AI Really Review Low-Level C? What I Learned from Reviewing a Custom `printf`

## 1. Introduction

Reimplementing `printf` in C is more than making text appear on the screen. A working version must walk through a format string, decide when ordinary characters become conversion instructions, retrieve variadic arguments using the correct types, and return an accurate output count. Small mistakes in any of those steps can produce incorrect output or undefined behavior.

For this review, I used our team's holbertonschool-printf implementation(https://github.com/youhavetoforgiveurself/holbertonschool-printf), accessed through my fork. The project was originally done in a team, but this analysis is individual. The implementation is separated into `_printf.c`, `_putchar.c`, `print_handlers.c`, `print_integer.c`, and `main.h`, with a `README.md` describing its scope.

I asked Gemini to act as a reviewer, not a programmer. The goal was to assess the quality of its feedback: what it got right, what it left out, and which claims needed stronger evidence. I did not change the original source code as part of this review.

## 2. Focus Area: Format String Parsing & Specifier Resolution

I selected Format String Parsing & Specifier Resolution because parsing is the part that decides what the entire function will do. If `_printf` reads a `%` incorrectly, consumes the wrong argument, or counts output that was not actually written, the error can affect the entire result.

In this implementation, `_printf.c` walks through the format string and sends conversion characters to `print_specifier()` in `print_handlers.c`. The required conversions are `%c`, `%s`, `%%`, `%d`, and `%i`.

I focused on how those are detected, what happens at the end of a malformed format, how unknown specifiers are handled, and how return counts travel back through the functions. I also considered the other files for memory safety, integer handling, and output efficiency.

## 3. AI Prompt — Exact Prompt Used

The following is the verbatim prompt preserved from the earlier AI-review step.

> Act as a critical C code reviewer, not as a code author or refactoring assistant. Review the entire existing `printf` implementation in the following repository: https://github.com/youhavetoforgiveurself/holbertonschool-printf (branch `main`). Read all six files: `_printf.c`, `_putchar.c`, `print_handlers.c`, `print_integer.c`, `main.h`, and `README.md`. Do not assume another version of the code is present.
>
> My selected primary focus is **Format String Parsing & Specifier Resolution**. Analyze the parsing loop, detection and dispatch of `%` specifiers, treatment of ordinary characters, malformed format strings, unsupported specifiers, output counts, and relevant failure paths in depth. Review the remainder of the codebase at a higher level.
>
> Evaluate: (1) code structure and readability; (2) logical correctness; (3) memory safety, variadic arguments, and other low-level C concerns; (4) edge cases and undefined or implementation-defined behavior; and (5) efficiency and architectural decisions. Assess findings against the original Holberton constraints: `%c`, `%s`, `%%`, `%d`, `%i`; standard output; return the number of characters printed; only authorized calls such as `write` and `va_*` macros; no global variables; at most five functions per file; GNU89 compilation and Betty style. Flags, width, precision, length modifiers, and output buffering are not required.
>
> For each finding, identify the relevant file/function, explain the technical reasoning and impact, and distinguish confirmed source behavior from potential risks, out-of-scope features, and unverified claims. Do not rewrite, optimize, refactor, or automatically fix the source. Do not provide replacement code or patches. Do not modify any repository files. Give a complete structured review and clearly state which checks were actually executed.

## 4. Summary of AI Feedback

The AI's overall assessment was that the code is small and reasonably organized. `_printf()` drives the process, `print_specifier()` selects the output path, `print_string()` handles text, `print_integer()` and `print_unsigned()` handle decimal digits, and `_putchar()` writes one character to standard output.

This division of responsibility makes the flow easier to trace, although good organization alone is not proof of correctness.

The review highlighted five main points about parsing:

- The five required conversions are dispatched.
- A trailing `%` leads to an error return.
- Unknown specifiers such as `%q` are printed literally.
- Unusual `write()` results could affect character counts.
- Very large output could overflow signed integer counters.

Outside the focus area, the AI discussed `va_list`, the unsigned-number technique used for negative integers, the lack of dynamic allocation, and the cost of calling `write()` for every character.

These observations were not all equally strong. Some described code directly; others were conditional risks or general architectural comments. That difference became the most important part of the critique.

## 5. Critical Evaluation of the AI Feedback

### What the AI got right

**Required conversions**

The source-level observation is useful: ordinary characters are printed directly, while `%` introduces a call to the specifier dispatcher.

`%c` retrieves an `int` because of C's default argument promotions, `%s` retrieves a string pointer, `%d` and `%i` retrieve signed integers, and `%%` needs no additional argument.

The important limit is that reading these branches in the source confirms the intended design, not that every possible runtime input has been tested.

**Trailing percent handling**

The parser checks whether a `%` is followed immediately by the terminating `\0`. Returning `-1` in that case avoids attempting to resolve a missing conversion character.

The AI was right to recognize this check, although text preceding the error may already have been printed. Also, it is an implementation policy for a malformed input, not a promise of universal standard-library behavior.

**Signed integers and `INT_MIN`**

The integer printer uses unsigned arithmetic to obtain the magnitude of a negative `int`, rather than directly evaluating `-INT_MIN` in signed arithmetic.

That is a meaningful low-level observation: negating the most negative `int` can overflow, so the distinction matters.

### Where I disagreed or wanted more evidence

**Unknown specifiers are not automatically a project failure**

The AI accurately reported that an unsupported conversion such as `%q` is printed as `%q`.

I disagree with calling that a required bug or a standard-compatibility violation. The Holberton mandatory tasks only require `%c`, `%s`, `%%`, `%d`, and `%i`; flags, width, precision, and length modifiers are not required.

The earlier AI review actually acknowledged that limitation. Its finding is useful as a description of behavior, but a claim that this fallback must be changed would need an additional requirement or test.

**A zero-byte write is a hypothesis, not a demonstrated failure**

The AI noticed that the string printer checks whether `_putchar()` returns `-1`, then counts the character.

If a one-byte write were instead to return `0`, counting that byte would be wrong. The conditional logic makes sense.

But we did not reproduce that return value or establish that it would occur for the standard-output conditions being tested.

I would label this an *unverified low-level edge case*, not a confirmed production bug.

**Counter overflow was a good catch, but the analysis was incomplete**

The AI flagged the `int` total-output count.

If the program adds enough characters to exceed `INT_MAX`, signed overflow would be undefined behavior in C.

But it missed a related issue in the traversal itself: the parser's index and the string printer's index also use signed `int` values.

Extremely long input could expose those limits before or alongside the returned count.

These are real concerns about the chosen integer types, but the review did not reproduce an input large enough to trigger them.

### Other parts of the codebase

**Variadic arguments**

The review correctly explained the roles of `va_start`, `va_arg`, and `va_end`.

With variadic functions, the caller must supply the number and type of arguments expected by the format.

Passing an incompatible type or too few arguments can lead to undefined behavior. That warning is useful, but it should not automatically be blamed on the implementation when the caller violates the API contract.

**Memory and pointers**

The inspected code does not allocate dynamic output buffers with `malloc()`, so there is no evidence of a leaking heap buffer.

However, absence of allocation is not the same thing as complete memory safety.

`%s` still relies on the caller providing a valid string pointer; an invalid non-NULL pointer can cause unsafe access.

The AI was right to keep those claims separate.

**Efficiency**

`_putchar()` calls `write(1, &c, 1)` for each character. That can result in many system calls for large output.

However, the original assignment explicitly says that reproducing standard `printf` buffering is unnecessary.

I disagree with treating the lack of a buffer as a failed requirement. It is a reasonable simplicity-versus-performance trade-off for this particular exercise.

**Style and validation**

The AI noted a clear separation of files and appropriate declarations in `main.h`.

Those are helpful observations, but they are not a substitute for actually running Betty, compiling the exact fork, or comparing output against a reliable test suite.

### Evidence and limits of this critique

The earlier review inspected the public GitHub source and reported compilation and basic runtime checks on a **manually reconstructed local copy**, not a byte-for-byte checkout of the fork.

It did **not** establish that Betty, Valgrind, sanitizers, or the official Holberton checker passed. Nor did it reproduce the zero-byte-write scenario or the extreme overflow case.

My judgments above distinguish source-level findings from those untested scenarios; they are not claims of additional tests being completed for this blog post.

## 6. Reflection on AI as a Reviewer

The strongest part of using AI here was its ability to follow several connected functions and turn the code into a review checklist.

It brought attention to return-value conventions, argument types, malformed format strings, and boundary conditions that are easy to overlook while reading individual files.

Its limitations were just as important.

AI can make a plausible explanation sound more certain than the evidence supports. It may describe an edge case without showing that it is reachable, or suggest an improvement that is unnecessary under the project's rules.

It can also miss related issues: the count-overflow observation was useful, but the signed traversal indexes deserved attention too.

Low-level C makes this especially risky because undefined behavior, pointer validity, and system-call results cannot be settled by style feedback.

An AI review should produce questions worth testing, not replace compilation, targeted tests, tools such as Valgrind, or independent reasoning.

For this assignment, I found it more useful to challenge the review than to accept its overall verdict.

## 7. Conclusion

AI can be a useful **first reviewer** for systems code.

It can summarize architecture, identify suspicious paths, and help plan edge-case tests. But I would not trust it as the final authority on whether a C implementation is correct or safe.

My main takeaway from this `printf` review is simple: separate **what the source proves**, **what a test demonstrates**, and **what the AI only suspects**.

Then compare every finding with the actual assignment requirements.

AI feedback becomes valuable when a programmer checks it critically—not when it is treated as a verdict.

## 8. Changes after mentor feedback

The original review above was based on the previous implementation.
After receiving my mentor's feedback, I made a few changes to
improve the project.

I replaced the conditional dispatcher with function pointers.
Each specifier is now matched with its handler, making the code
easier to extend.

I also added a comment explaining why unsigned arithmetic is
used to handle INT_MIN safely without signed overflow.

My teammate committed the original implementation, while my
individual work focused on reviewing the code and AI feedback.
During the revision, I updated the dispatcher, header file,
comments and documentation.

Independent tests on a reconstructed copy of the source covered
the required specifiers, return values and edge cases.

These changes helped me understand the full program better and
the importance of clear documentation and code structure.

---

**Codebase:** https://github.com/youhavetoforgiveurself/holbertonschool-printf
