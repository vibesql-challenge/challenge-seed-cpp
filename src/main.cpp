/**
 * SQL Database Challenge - C++ Starter
 *
 * This is a minimal REPL skeleton that implements the protocol expected by
 * the SQLLogicTest runner. Your job is to replace the "not implemented"
 * responses with actual SQL execution.
 *
 * Protocol:
 * - Read SQL from stdin (one statement at a time, ending with semicolon)
 * - After receiving a blank line, execute the accumulated SQL
 * - Output results as tab-separated values, one row per line
 * - Output a blank line to signal end of results
 * - For errors, output "Error: <message>" then a blank line
 *
 * See CLAUDE.md for implementation tips and suggested approach.
 */

#include <iostream>
#include <sstream>
#include <string>
#include <algorithm>

// Forward declarations
void execute_sql(const std::string& sql);
std::string first_word(const std::string& sql);
std::string trim(const std::string& str);

int main() {
    std::string line;
    std::string sql_buffer;

    while (std::getline(std::cin, line)) {
        // Empty line signals end of statement - time to execute
        if (line.empty()) {
            if (!sql_buffer.empty()) {
                execute_sql(trim(sql_buffer));
                sql_buffer.clear();
            }
            continue;
        }

        // Accumulate SQL
        if (!sql_buffer.empty()) {
            sql_buffer += ' ';
        }
        sql_buffer += line;
    }

    // Handle any remaining SQL
    if (!sql_buffer.empty()) {
        execute_sql(trim(sql_buffer));
    }

    return 0;
}

/**
 * Execute a SQL statement and write results to stdout.
 *
 * This is where you implement your database!
 *
 * For successful queries, output:
 * - Result rows as tab-separated values
 * - One row per line
 * - Blank line to signal end
 *
 * For successful statements (CREATE, INSERT, etc.):
 * - Just output a blank line
 *
 * For errors:
 * - Output "Error: <message>"
 * - Then a blank line
 */
void execute_sql(const std::string& sql) {
    // Remove trailing semicolon for parsing
    std::string clean_sql = sql;
    while (!clean_sql.empty() && (clean_sql.back() == ';' || clean_sql.back() == ' ')) {
        clean_sql.pop_back();
    }

    if (clean_sql.empty()) {
        // Empty statement - just acknowledge
        std::cout << std::endl;
        std::cout.flush();
        return;
    }

    // TODO: Implement your SQL database here!
    //
    // Suggested classes/modules to create:
    //
    // class Parser;     // Parse SQL into AST
    // class Value;      // SQL types: Integer, Real, Text, Null
    // class Table;      // In-memory table storage
    // class Executor;   // Execute queries
    //
    // Start with these milestones:
    //
    // 1. SELECT <literal>
    //    - "SELECT 1" -> outputs "1"
    //    - "SELECT 'hello'" -> outputs "hello"
    //
    // 2. CREATE TABLE, INSERT, basic SELECT
    //    - Store tables in std::unordered_map<std::string, Table>
    //    - Table = std::vector<Row>, Row = std::vector<Value>
    //
    // 3. WHERE clauses
    //    - Filter rows based on predicates
    //
    // 4. JOINs
    //    - Start with CROSS JOIN, then INNER JOIN
    //
    // 5. Aggregates
    //    - COUNT, SUM, AVG, MIN, MAX
    //    - GROUP BY, HAVING
    //
    // 6. Subqueries
    //    - Scalar subqueries in SELECT
    //    - IN (subquery)
    //    - EXISTS
    //
    // For now, we just return "not implemented" for everything:

    std::cout << "Error: not implemented - " << first_word(clean_sql) << std::endl;
    std::cout << std::endl;
    std::cout.flush();
}

/**
 * Get the first word of a SQL statement (for error messages)
 */
std::string first_word(const std::string& sql) {
    std::string trimmed = trim(sql);
    size_t pos = trimmed.find(' ');
    if (pos == std::string::npos) {
        return trimmed;
    }
    return trimmed.substr(0, pos);
}

/**
 * Trim whitespace from both ends of a string
 */
std::string trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}
