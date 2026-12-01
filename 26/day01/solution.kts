import java.io.File;

// val lines = File("sample.txt").readLines()
val lines = File("input.txt").readLines()

fun part1(input: List<String>): Int {
  val cnt = mutableMapOf<String, Int>().withDefault { 0 }
  for (num in input) {
    cnt[num] = cnt.getValue(num) + 1;
  }
  val ids = cnt.values.sortedDescending();
  var ans = 1;
  for ((k, v) in cnt) {
    if (v in listOf(ids[0], ids[1], ids[2])) {
      ans *= k.toInt();
    }
  }
  return ans;
}

fun part2(input: List<String>): Int {
  val cnt = mutableMapOf<String, Int>().withDefault { 0 }
  for (num in input) {
    cnt[num] = cnt.getValue(num) + 1;
  }
  val ids = cnt.values.sorted();
  var ans = 1;
  for ((k, v) in cnt) {
    if (v in listOf(ids[0], ids[1], ids[2])) {
      ans *= k.toInt();
    }
  }
  return ans;
}

println("Part 1: ${part1(lines)}")
println("Part 2: ${part2(lines)}")
