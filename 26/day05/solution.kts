import java.io.File;

val lines = File("input.txt").readLines()

fun part1(input: List<String>): Int {
  return input.size;
}

fun part2(input: List<String>): Int {
  return input.count;
}

println("Part 1: ${part1(lines)}")
println("Part 2: ${part2(lines)}")
