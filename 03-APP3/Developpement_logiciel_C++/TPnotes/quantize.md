# C++ - Quantize

## Submission Guidelines

This lab must be completed **individually**.
You may search for information online. For this, prefer using [cppreference](https://cppreference.com).
**Any use of artificial intelligence tools or services, even if integrated in your IDE, is strictly prohibited and will result in a grade of 0, with no possibility of appeal.**

Your submission must consist of a single `cpp` file, renamed as `quantize_FIRSTNAME_LASTNAME_CLASSGROUP.cpp`, to be sent to your instructor at the following email address:

**Email:** joel.falcou@lisn.fr

**Warning:** Do **not** modify the signature of the functions already provided.

**Submission deadline:** The assignment must be sent by email **BEFORE** the end of the session. Every 5 minutes of delay will cost **-2 points**. Make sure to verify that the email has been sent correctly before leaving.

Your email subject must be `[CLASSGROUP] TP Quantize LASTNAME FirstName`.

**Warning:** Do not send executable files by email. The university mail service will block them. The late submission penalty will still apply in this case.

## Subject

In this lab, you will work with 4D points, implement distance calculations, and use STL algorithms to manipulate collections of points.

## Part 1: Creating and Displaying Points

Create a 4D point structure that stores its coordinates as single-precision floating-point numbers (`float`).

Define a function to create a point with random coordinates between 0 and 1. It should have the following signature:

```cpp
point4D randomPoint();
```

Use the random number generators provided by C++11 in `<random>` (see cppreference).

Overload the output stream operator `<<` to display a 4D point coordinates :
```cpp
std::ostream& operator<<(std::ostream&, point4D const&);
```

Combine `std::generate_n`, the iterator returned by `std::back_inserter`, and the `randomPoint` function to fill a vector of type `std::vector<point4D>` with 5 random points. *(Note: the resulting code should not exceed one statement.)*

Combine `std::for_each` with a lambda function that prints a point to standard output to display the contents of the previous vector. *(Note: the resulting code should not exceed one statement.)*

## Part 2: Path Length

Define a function `dist` that calculates the Euclidean distance between two 4D points:

```cpp
double dist(point4D const&, point4D const&);
```

Define a function `pathLength` that takes a vector of type `std::vector<point4D>` as argument and returns the length of the closed path passing through all points in the vector (in vector order). Use `std::for_each` for this.

Propose an alternative version of `pathLength` that uses `std::accumulate`.

## Part 3: Quantization

Define a function `quantize` that takes a point as argument and returns a point whose coordinates have been rounded down to the nearest 0.1. For example, for the point `(0.234, 0.456, 0.678, 0.254)`, the function should return `(0.2, 0.4, 0.6, 0.2)`.

Define a strict comparison operator `lt` that takes two 4D points as arguments and performs a strict lexicographic comparison on their quantized versions (using `quantize`).

Try to define an ordered set of points using `lt` as follows:

```cpp
using point_set = std::set<point4D, lt>;
```

Unfortunately, C++ does not allow using a function directly as the second template parameter of `std::set`. Therefore, define a class with a single `operator()` member function that calls `lt` to compare two points, and use this class to define `point_set`.

Create a vector of 10,000 random points. Combine `std::copy` and `std::inserter` to transform the vector into an ordered set of type `point_set`. Display the size of the resulting set.
