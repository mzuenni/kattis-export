import java.util.PriorityQueue

class ShortestTree(
    val p: IntArray,
    val d: LongArray
)

fun dijkstra(g: List<List<Pair<Int, Int>>>): ShortestTree {
    val d = LongArray(g.size) { Long.MAX_VALUE }
    d[0] = 0
    val p = IntArray(g.size) { -1 }
    data class V(val d: Long, val v: Int) : Comparable<V> {
        override fun compareTo(other: V): Int {
            return this.d.compareTo(other.d)
        }
    }
    val q = PriorityQueue<V>()
    q.add(V(0L, 0))
    while (!q.isEmpty()) {
        val (dd, v) = q.poll()
        if (dd != d[v]) continue
        for ((u, w) in g[v]) {
            if (d[u] > d[v] + w) {
                d[u] = d[v] + w
                p[u] = v
                q.add(V(d[u], u))
            } else if (d[u] == d[v] + w) {
                p[u] = v
            }
        }
    }
    return ShortestTree(p, d)
}

fun main() {
    val (n, m) = readInts()
    val g = List(n) { mutableListOf<Pair<Int, Int>>() }
    val gr = List(n) { mutableListOf<Pair<Int, Int>>() }
    repeat(m) {
        val (a, b, w) = readInts()
        g[a-1].add(b-1 to w)
        gr[b-1].add(a-1 to w)
    }
    val s1 = dijkstra(gr)
    val s2 = dijkstra(g)

    val children1 = List(n) { mutableListOf<Int>() }
    for (v in 1 until n) {
        children1[s1.p[v]].add(v)
    }

    val degs2 = IntArray(n) { 0 }
    for (v in 1 until n) {
        degs2[s2.p[v]]++
    }

    val byD = IntArray(n) { 0 }
    for (v in 0 until n) {
        byD[degs2[v]]++
    }
    val banned = IntArray(n) { 0 }
    fun process(v: Int, diff: Int) {
        if (banned[v] == 0) {
            byD[degs2[v]] += diff
            val p = s2.p[v]
            if (p != -1) {
                if (banned[p] == 0) byD[degs2[p]]--
                degs2[p] += diff
                if (banned[p] == 0) byD[degs2[p]]++
            }
        }
    }
    fun ban(v: Int) {
        process(v, -1)
        banned[v]++
        process(v, 1)
    }
    fun unban(v: Int) {
        process(v, -1)
        banned[v]--
        process(v, 1)
    }

    var answer = mutableListOf<Int>()
    var depth = 0
    val dfs = DeepRecursiveFunction { v ->
        val toBan = mutableListOf<Int>()
        if (v != 0) toBan.add(v)
        for ((u, w) in g[v]) {
            if (w < s1.d[v] + s2.d[u]) {
                toBan.add(u)
            }
        }
        toBan.forEach { ban(it) }
        if (depth == n || (byD[0] == 1 && banned[0] == 0 && depth + byD[1] + byD[0] == n)) {
            answer.add(v)
        }
        depth++
        for (u in children1[v]) {
            callRecursive(u)
        }
        depth--
        toBan.forEach { unban(it) }
    }

    dfs(0)

    println(answer.size)
    println(answer.joinToString(" ") { (it+1).toString()})
}

private fun readLn() = readln()
private fun readInt() = readLn().toInt()
private fun readLongs() = readStrings().map { it.toLong() }
private fun readStrings() = readLn().split(" ")
private fun readInts() = readStrings().map { it.toInt() }