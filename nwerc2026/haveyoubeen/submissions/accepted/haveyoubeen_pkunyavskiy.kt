fun main() {
    println(1 + readln().map { "NWERC".indexOf(it) }.zipWithNext().count { (a, b) -> a >= b })
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }