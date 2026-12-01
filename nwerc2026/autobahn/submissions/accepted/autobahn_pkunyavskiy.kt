fun main() {
    println(List(readInt()) { readInts() }
        .sortedWith(compareBy({ it[1] }, { it[0] }))
        .zipWithNext { (x1, v1), (x2, v2) ->
            if (v1 == v2) 0.0 else (x1 - x2) * 1.0 / (v2 - v1)
        }.max())
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }