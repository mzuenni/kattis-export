fun main() {
    val n = readInt()
    val a = readInts().invert()
    val b = readInts().invert()
    val r = IntArray(n)
    for (i in 0 until n) {
        r[(a[i] - b[i] + n) % n]++
    }
    println(n - r.max())
}

fun List<Int>.invert(): IntArray {
    val a = IntArray(size) { 0 }
    for ((i, v) in withIndex()) {
        a[v - 1] = i
    }
    return a
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }