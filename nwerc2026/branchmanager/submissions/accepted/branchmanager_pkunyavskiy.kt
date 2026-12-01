fun main() {
    val (n, k) = readInts()

    val dp = List(n) { DoubleArray(k + 1) { 0.0 } }
    val ps = listOf(-1) + readInts().map { it - 1 }

    for ((i, p) in ps.withIndex().reversed()) {
        dp[i][0]++
        if (p != -1) {
            dp[p][0] += dp[i][0]
        }
    }

    for ((i, p) in ps.withIndex().reversed()) {
        if (p != -1) {
            for (j in 0..k) {
                for (s in j..k) {
                    dp[p][s] = maxOf(dp[p][s], dp[p][0] - dp[i][0] + dp[i][j] * (s - j + 1))
                }
            }
        }
    }

    println(dp[0][k])
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }