fun main() {
    val (h, w) = readInts()
    fun type(i: Int, j: Int) = (i + j - j % 2) % 4
    val s = List(h) { readln().toCharArray() }

    val t = (0 until 4).maxBy { t ->
        s.indices.sumOf { i ->
            s[i].indices.sumOf { j ->
                if (s[i][j] == '.' && type(i, j) == t) 1 else 0.toInt()
            }
        }
    }
    for (i in 0 until h) {
        for (j in 0 until w) {
            if (type(i, j) != t) {
                s[i][j] = '#'
            }
        }
    }
    println(s.joinToString("\n") { it.concatToString() })
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }