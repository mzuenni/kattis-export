import kotlin.math.*

fun caesar(s: String, k: Int): String {
    return s.map { (97 + (it.code - 71 + k) % 26).toChar() }
        .joinToString(separator = "")
}

fun main() {
    val who = readLine()
    if (who == "Anna") {
        val s = readLine()!!
        println(caesar(s, -4) + " " + caesar(s, 4))
    } else if (who == "Ben") {
        val s = readLine()!!
        println(caesar(s, 6) + " " + caesar(s, -6))
    } else {
        val (s, t) = readLine()!!.split(' ')
        for (k in -12..12) {
            if (caesar(s, k) == t) {
                println(if (abs(k) == 8) "Anna" else "Ben")
                println(caesar(s, k/2))
            }
        }
    }
}
