fun main() {
    val (n, w, d) = readInts()
    val a = readInts().toIntArray()

    var l = 0.0
    var r = 2 * d.toDouble()
    repeat(60) {
        val m = (l + r) / 2

        val dpFull = IntArray(1 shl n)
        val dpPart = IntArray(1 shl n)

        for (i in 0 until (1 shl n)) {
            for (j in 0 until n) {
                if ((i and (1 shl j)) == 0) {
                    val np = (dpPart[i] + a[j]).toLong()
                    val nextFull = dpFull[i] + if (np >= m) 1 else 0
                    val nextPart = if (np >= m) 0 else np.toInt()
                    val ni = i or (1 shl j)
                    if (dpFull[ni] < nextFull) {
                        dpFull[ni] = nextFull
                        dpPart[ni] = nextPart
                    } else if (dpFull[ni] == nextFull && dpPart[ni] < nextPart) {
                        dpPart[ni] = nextPart
                    }
                }
            }
        }

        val count = dpFull.last()
        val cover = a.sumOf { it.toDouble() } + (count + 1).toDouble() * (2 * d - m)
        if (cover >= w) {
            l = m
        } else {
            r = m
        }
    }
    println("${l / (2 * d)}")
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }