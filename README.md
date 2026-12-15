# Counting binary 3 × 5 maximum rank distance codes

We obtain **390** equivalence classes of binary linear 3 × 5 codes of minimum rank distance three and size 32. [Read the three-page note](output/pdf/count390.pdf).

The table in [Sheekey, arXiv:1808.08854v1, §3.3](https://arxiv.org/pdf/1808.08854v1#page=6) lists 368. Our comparison refers only to that preprint. We have not checked the corresponding table in the [journal article](https://doi.org/10.1007/s10623-019-00637-6). We use invertible row and column changes. In the square-matrix formulation this is the correspondence of Theorem 4 of the preprint, excluding transposition. We welcome checks of the equivalence convention and of both counts.

## Verify the 390 examples

With Python 3.10 or newer, run in this directory with assertions enabled.

```sh
python3 -B verify.py
```

Each line of [reps.txt](reps.txt) contains two decimal integers A and B. They represent binary 5 × 5 matrices with bit 5j+i in row i, column j, starting at zero. For each five-bit column v, stack the transposes of v, Av and Bv. The resulting 32 rectangular matrices form one code. The verifier checks all seven full-rank conditions and computes an invariant from traces of matrix products across all 168 ordered bases. It requires exactly 390 distinct multisets of eight-bit trace tuples. It compares full multisets, so a hash collision cannot merge distinct profiles.

## Count from scratch

With a C++17 compiler, run the following commands.

```sh
c++ -std=c++17 -O3 -Wall -Wextra count.cpp -o count
./count > actual.txt
diff -u run.txt actual.txt
```

No files are read by the executable. It tabulates invertibility on all 33,554,432 binary 5 × 5 matrices, using about 32 MiB for the table. For each of eight companion matrices it enumerates admissible second matrices and takes the least in each centralizer orbit. In [run.txt](run.txt), columns one through four are the companion mask, centralizer order, count of second matrices and count of pair classes. The 63,312 pair classes have fixed counts 63,312, 0, 36, 0 and 4 under row operations of orders 1, 2, 3, 4 and 7. Burnside’s lemma gives the exact count.

For a clean test in a temporary build directory, run `sh test.sh`. With Clang, a second check is `sh test.sh -O1 -fsanitize=address,undefined -fno-sanitize-recover=all`. Both methods use only the standard library. No internet connection is needed.

## Note and provenance

The PDF is included. To rebuild it use pdfLaTeX and Python with ReportLab and pypdf installed. Run `sh draft.sh` and then `python3 -B finish.py`.

Jitendra Prajapati directed the project and supplied the research context through [his work on Ferrers diagram codes](https://arxiv.org/abs/2608.08478v2). OpenAI Codex identified the discrepancy, developed the argument and programs, ran the checks and prepared the note. The two calculations come from this project. Independent review and any assessment of priority remain open.
