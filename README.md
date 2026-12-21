# LeetCode Solutions

Production-quality C++ solutions to [LeetCode](https://leetcode.com/problemset/) problems.

## Usage

Each file is named `<number>_<Problem_Name>.cpp` and contains the problem statement and a `Solution` class.

The solutions are designed to run on LeetCode: paste the `Solution` class into the problem's submission page. LeetCode provides the full test cases for each problem. Some files include a commented-out main() for running locally.

## Conventions

### Input validation

Some solutions include input validation that LeetCode doesn't require. These check the structural invariants of the problem (for example, that a vector's length must equal 2), not LeetCode's judge-specific limits, such as maximum input size or value ranges.

Solutions without validation rely on the problem's stated constraints.

### Error handling

Validation failures throw `std::invalid_argument`, in line with the ISO C++ Core Guidelines' preference for exceptions.

In exception-free codebases (such as those following Google style or JSF AV C++), the same checks would return a status type instead, such as `absl::StatusOr<T>` or C++23 `std::expected<T, E>`.
