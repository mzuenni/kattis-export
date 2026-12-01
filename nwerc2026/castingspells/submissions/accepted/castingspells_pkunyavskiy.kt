private val bc = DoubleArray(512) { 1.0 / (1 shl it.countOneBits()) }

class Searcher(private val bits: Int) {
    private val m = bits / 2
    private val counts = DoubleArray(1 shl bits)
    fun add(v: Int) {
        for (d in 0 until (1 shl m)) {
            counts[v xor d] += bc[d]
        }
    }
    fun get(x: Int): Double {
        var r = 0.0
        for (d in 0 until (1 shl (bits - m))) {
            r += counts[(x xor (d shl m))] * bc[d]
        }
        return r
    }
}

fun main() {
    val (n, s) = readInts()
    val names = readStrings().reversed().withIndex().associate { it.value to (1 shl it.index) }
    val known = IntArray(n) { readStrings().drop(1).sumOf { names[it]!! } }

    val result = DoubleArray(n) { 1.0 }

    val ds = Searcher(s)
    for ((i, k) in known.withIndex()) {
        result[i] += ds.get(k)
        ds.add(k)
    }

    for (b in 0 until s) {
        val ds = Searcher(s - b - 1)
        for (k in known) {
            if (k and (1 shl b) != 0) {
                ds.add(k shr (b + 1))
            }
        }
        for ((i, k) in known.withIndex()) {
            if ((k and (1 shl b)) == 0) {
                result[i] += ds.get(k shr (b + 1)) * 0.5
            }
        }
    }
    println(result.joinToString(" ") { it.toString() })
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }