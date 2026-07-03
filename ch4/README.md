# Ch4 exercises

## 4.1

### 4.1-1
Any `m x n` matrix can be broken into 4 components to be multiplied by an `n x m` matrix as long as `m > 1` and `n > 1` . Matrix a = [a11, a12; a21, a22]
- a11 has size `= floor(m/2) x floor(n/2)`
- a12 has size `= floor(m/2) x ceil(n/2)`
- a21 has size `= ceil(m/2) x floor(n/2)`
- a22 has size `= ceil(m/2) x ceil(n/2)`

To make this simpler, we can say the size of the problem is `p = max(m, n)`.
- `floor(p/2) <=` size of a11 `<= ceil(p/2)`
- `floor(p/2) <=` size of a12 `<= ceil(p/2)`
- `floor(p/2) <=` size of a21 `<= ceil(p/2)`
- `floor(p/2) <=` size of a22 `<= ceil(p/2)`

I think we can ignore the floor and ceiling functions when creating the recurrence relation, because `floor(p/2)` and `ceil(p/2)` decrease at the same rate as `p/2`. Therefore the recurrence relation becomes `T(p) = 8T(p/2) + Θ(1)`.

For a square (`n x n`) matrix, `p = n`, and the recurrence relation becomes the same as the one that was proven for matrices with `n = 2^i`. Seems like `Θ(n^3)` to me.


### 4.1-2

To multiply a `kn x n` matrix by an `n x kn` matrix (or vice versa), `p = kn`. Therefore, using the recursive method for multiplying these matrices would result in `Θ(k^3 n^3)` time complexity.

We could also break down each input matrix into `k` `n x n` matrices, and then use the recursive method to multiply each of the `n x n` matrices, resulting in `k^2` total multiplications. The runtime for this option is `Θ(k^2 n^3)`.

Both methods have asymptotically the same time complexity.


### 4.1-3

Copying a `n/2 x n/2` matrix takes `Θ((n/2)^2) = Θ(n^2)` time.

For each recursive call you would need to copy three `n/2 x n/2` matrices for the inputs into that recursive call (well, you would need to copy the subsections of A and B and then create a 0-matrix for C), and then you would need to copy one `n/2 x n/2` matrix from the output (C).

`T(n) = 8T(n/2) + 8*(3+1)*Θ(n^2) = 8T(n/2) + Θ(n^2)`


Recurrence tree:

```
[n]
8 * [n/2]
64 * [n/4]
...
(8^{log_2(n)} = 4^n) * [1]
```
???


### 4.1-4

