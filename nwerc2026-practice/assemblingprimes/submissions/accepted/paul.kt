import kotlin.random.Random

fun isPrime(n: Long): Boolean {
    return n >= 2 && (2..1234567).all { it >= n || n % it != 0L }
}

fun solve(digits: List<Int>): Long? {
    for (i in 0..800) {
        val k = Random.nextInt(12 - digits.size)
        var ds = digits.toMutableList()
        for (j in 0..<k) {
            ds.add(digits[Random.nextInt(digits.size)])
        }
        ds.shuffle()
        val n = ds.fold(0L) { n, d -> 10*n + d }
        if (ds[0] > 0 && isPrime(n)) {
           return n
        }
    }
    return null
}

fun main() {
    readLine()
    val digits = readLine()!!.split(' ').map { it.toInt() }
    println(solve(digits) ?: "impossible")
}
