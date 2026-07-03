package com.semaphoreci.demo.extended

import java.util.Locale
import java.util.UUID

object ExtendedTextUtils {
    fun normalize(value: String?): String {
        if (value == null) {
            return ""
        }
        return value.trim().toLowerCase(Locale.US)
    }

    fun stableId(vararg parts: String): String {
        val builder = StringBuilder()
        for (part in parts) {
            builder.append(part.trim().toLowerCase(Locale.US)).append('|')
        }
        return UUID.nameUUIDFromBytes(builder.toString().toByteArray()).toString()
    }

    fun tokenize(text: String?): List<String> {
        if (text == null || text.trim().isEmpty()) {
            return emptyList()
        }
        val result = ArrayList<String>()
        val builder = StringBuilder()
        for (ch in text) {
            if (ch.isLetterOrDigit() || ch == '-' || ch == '_') {
                builder.append(ch.toLowerCase())
            } else if (builder.isNotEmpty()) {
                result.add(builder.toString())
                builder.setLength(0)
            }
        }
        if (builder.isNotEmpty()) {
            result.add(builder.toString())
        }
        return result
    }

    fun containsAllTokens(text: String?, tokens: List<String>): Boolean {
        val normalized = normalize(text)
        for (token in tokens) {
            if (!normalized.contains(normalize(token))) {
                return false
            }
        }
        return true
    }

    fun joinNonBlank(parts: List<String>, separator: String): String {
        val result = ArrayList<String>()
        for (part in parts) {
            if (part.trim().isNotEmpty()) {
                result.add(part.trim())
            }
        }
        return result.joinToString(separator)
    }

    fun escapeCsv(value: String?): String {
        if (value == null) {
            return ""
        }
        val needsQuotes = value.contains(',') || value.contains('"') || value.contains('\n')
        val escaped = value.replace("\"", "\"\"")
        return if (needsQuotes) "\"" + escaped + "\"" else escaped
    }

    fun splitCsvLine(line: String): List<String> {
        val result = ArrayList<String>()
        val current = StringBuilder()
        var quoted = false
        var i = 0
        while (i < line.length) {
            val ch = line[i]
            if (ch == '"') {
                if (quoted && i + 1 < line.length && line[i + 1] == '"') {
                    current.append('"')
                    i += 1
                } else {
                    quoted = !quoted
                }
            } else if (ch == ',' && !quoted) {
                result.add(current.toString())
                current.setLength(0)
            } else {
                current.append(ch)
            }
            i += 1
        }
        result.add(current.toString())
        return result
    }

    fun truncateMiddle(value: String, maxLength: Int): String {
        if (maxLength <= 3 || value.length <= maxLength) {
            return value
        }
        val left = (maxLength - 3) / 2
        val right = maxLength - 3 - left
        return value.substring(0, left) + "..." + value.substring(value.length - right)
    }

    fun asDisplayPercent(value: Double): String {
        val bounded = when {
            value < 0.0 -> 0.0
            value > 1.0 -> 1.0
            else -> value
        }
        return String.format(Locale.US, "%.1f%%", bounded * 100.0)
    }

    fun padLeft(value: String, length: Int, pad: Char): String {
        if (value.length >= length) {
            return value
        }
        val builder = StringBuilder()
        while (builder.length + value.length < length) {
            builder.append(pad)
        }
        builder.append(value)
        return builder.toString()
    }

    fun safeInt(value: String?, defaultValue: Int): Int {
        if (value == null) {
            return defaultValue
        }
        return try {
            value.trim().toInt()
        } catch (error: NumberFormatException) {
            defaultValue
        }
    }

    fun safeLong(value: String?, defaultValue: Long): Long {
        if (value == null) {
            return defaultValue
        }
        return try {
            value.trim().toLong()
        } catch (error: NumberFormatException) {
            defaultValue
        }
    }

    fun safeDouble(value: String?, defaultValue: Double): Double {
        if (value == null) {
            return defaultValue
        }
        return try {
            value.trim().toDouble()
        } catch (error: NumberFormatException) {
            defaultValue
        }
    }

    fun compactWhitespace(value: String?): String {
        if (value == null) {
            return ""
        }
        val builder = StringBuilder()
        var previousWhitespace = false
        for (ch in value.trim()) {
            if (ch.isWhitespace()) {
                if (!previousWhitespace) {
                    builder.append(' ')
                }
                previousWhitespace = true
            } else {
                builder.append(ch)
                previousWhitespace = false
            }
        }
        return builder.toString()
    }
}

object ExtendedMathUtils {
    fun clamp(value: Int, min: Int, max: Int): Int {
        if (value < min) {
            return min
        }
        if (value > max) {
            return max
        }
        return value
    }

    fun clampDouble(value: Double, min: Double, max: Double): Double {
        if (value < min) {
            return min
        }
        if (value > max) {
            return max
        }
        return value
    }

    fun weightedAverage(values: List<Pair<Double, Double>>): Double {
        var weightTotal = 0.0
        var valueTotal = 0.0
        for (pair in values) {
            valueTotal += pair.first * pair.second
            weightTotal += pair.second
        }
        if (weightTotal == 0.0) {
            return 0.0
        }
        return valueTotal / weightTotal
    }

    fun percentile(values: List<Double>, percentile: Double): Double {
        if (values.isEmpty()) {
            return 0.0
        }
        val sorted = values.sorted()
        val bounded = clampDouble(percentile, 0.0, 1.0)
        val index = Math.round((sorted.size - 1).toDouble() * bounded).toInt()
        return sorted[index]
    }

    fun rollingAverage(values: List<Double>, window: Int): List<Double> {
        if (window <= 0 || values.isEmpty()) {
            return emptyList()
        }
        val result = ArrayList<Double>()
        var i = 0
        while (i < values.size) {
            val start = Math.max(0, i - window + 1)
            var total = 0.0
            var count = 0
            var j = start
            while (j <= i) {
                total += values[j]
                count += 1
                j += 1
            }
            result.add(total / count.toDouble())
            i += 1
        }
        return result
    }

    fun median(values: List<Double>): Double {
        if (values.isEmpty()) {
            return 0.0
        }
        val sorted = values.sorted()
        val middle = sorted.size / 2
        return if (sorted.size % 2 == 0) {
            (sorted[middle - 1] + sorted[middle]) / 2.0
        } else {
            sorted[middle]
        }
    }

    fun safeRatio(numerator: Int, denominator: Int): Double {
        if (denominator == 0) {
            return 0.0
        }
        return numerator.toDouble() / denominator.toDouble()
    }

    fun normalizeToScore(value: Double, worst: Double, best: Double): Int {
        if (best == worst) {
            return 0
        }
        val raw = (value - worst) / (best - worst)
        return clamp((raw * 100.0).toInt(), 0, 100)
    }
}
