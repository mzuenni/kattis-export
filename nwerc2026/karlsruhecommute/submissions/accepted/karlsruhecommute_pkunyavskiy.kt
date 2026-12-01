fun main() {
    val (n, m, k) = readInts()
    val g = List(n) { mutableListOf<Int>() }
    repeat(m) {
        val l = readInts().drop(1).map { it - 1 }.let {
            (it + it.drop(1).dropLast(1).reversed())
        }
        for (i in l.indices) {
            g[l[i]].add(l[(i + k) % l.size])
            g[l[i]].add(l[(i + l.size - k % l.size) % l.size])
        }
    }
    val used = BooleanArray(g.size) { false }
    used[0] = false
    val dfs = DeepRecursiveFunction { v ->
        when {
            used[v] -> false
            v == n - 1 -> true
            else -> {
                used[v] = true
                for (u in g[v]) {
                    if (callRecursive(u))
                        return@DeepRecursiveFunction true
                }
                false
            }
        }
    }
    println(if (dfs(0)) {
        "possible"
    } else {
        "impossible"
    })
}

private fun readLn() = readLine()!!
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }