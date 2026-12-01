fun solve(): Boolean {
    val (_, k) = readLongs()
    val a = readInts().map { it * 2 }.sorted()
    val b = IntArray(a.size + 1)
    for ((i, v) in a.withIndex()) {
        val inFridge = maxOf(0, 2 * (i + 1) - v)
        if (inFridge > i + 1) return false
        b[i + 1 - inFridge]++
        b[i + 1]--
    }
    var cur = 0L
    var free = 0L
    for (i in b) {
        cur += i
        free += k - cur
        if (free < 0) return false
    }
    return true
}
fun main() {
    println(if (solve()) "possible" else "impossible")
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }