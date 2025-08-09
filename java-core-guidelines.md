
# Java Core Guidelines

A consolidated set of best practices for Java programming, inspired by the C++ Core Guidelines and distilled from:
- Effective Java (Joshua Bloch)
- Google Java Style Guide
- CERT Secure Coding Standard for Java
- Oracle Java Code Conventions
- SonarQube & PMD best practices

---

## 1. General Principles
- **Write clear, maintainable, and correct code** — readability is as important as performance.
- **Prefer simplicity over cleverness** — explicit code is easier to debug and maintain.
- **Fail fast** — detect and handle errors early in the execution flow.
- **Document intent** — write comments for *why*, not *what* (the code already shows *what*).

---

## 2. Code Style and Formatting
- **Indentation:** 2 spaces per indentation level (Google) or 4 spaces (Oracle); be consistent.
- **Braces:** Use K&R style; always use braces even for single statements.
- **Line length:** Limit to 100 characters.
- **Naming:**
  - Classes & Interfaces: `UpperCamelCase`
  - Methods & Variables: `lowerCamelCase`
  - Constants: `UPPER_SNAKE_CASE`
  - Packages: all lowercase, no underscores
- **One top-level class per file**, file name matches class name.
- **Avoid wildcard imports (`import java.util.*`)** — import specific classes.

---

## 3. Object-Oriented Design
- **Favor composition over inheritance** — inheritance should model "is-a" relationships.
- **Program to interfaces, not implementations**.
- **Encapsulate fields** — use private fields with getters/setters when needed.
- **Minimize mutability** — prefer `final` fields and immutable classes.
- **Avoid exposing internal representations** — return copies of mutable objects.

---

## 4. Methods and Parameters
- **Keep methods small and focused** — single responsibility principle.
- **Validate method parameters** — fail fast with `IllegalArgumentException` or `Objects.requireNonNull`.
- **Overload methods judiciously** — avoid ambiguity.
- **Use varargs carefully** — avoid overuse as it creates hidden array allocations.

---

## 5. Collections and Generics
- **Use generics** to ensure type safety (`List<String>` instead of `List`).
- **Prefer interfaces over concrete classes** when declaring variables (`List` not `ArrayList`).
- **Use `EnumSet`/`EnumMap`** instead of bit fields.
- **Avoid raw types** — always use parameterized types.

---

## 6. Exceptions
- **Use checked exceptions for recoverable conditions**, unchecked for programming errors.
- **Never swallow exceptions silently** — at minimum, log them.
- **Throw the most specific exception possible**.
- **Do not use exceptions for control flow**.
- **Always clean up resources** — use try-with-resources for `Closeable`/`AutoCloseable` objects.

---

## 7. Concurrency
- **Prefer higher-level concurrency utilities** (`java.util.concurrent`) over low-level `wait/notify`.
- **Avoid synchronization on non-final or publicly accessible objects**.
- **Minimize shared mutable state**.
- **Use immutable objects** for thread safety where possible.
- **Always document thread-safety guarantees**.

---

## 8. Security
- **Validate all inputs** — especially if from untrusted sources.
- **Avoid deserialization of untrusted data**.
- **Use parameterized SQL queries** to prevent SQL injection.
- **Do not hardcode secrets** — use secure configuration management.
- **Follow the principle of least privilege**.

---

## 9. Performance and Resource Management
- **Avoid premature optimization** — measure before optimizing.
- **Reuse objects** where appropriate, but avoid object pooling for short-lived objects (modern GC is efficient).
- **Be mindful of autoboxing** in performance-sensitive code.
- **Close resources** promptly (try-with-resources).
- **Use efficient data structures** for the task (e.g., `ArrayList` vs `LinkedList`).

---

## 10. Testing and Quality
- **Write unit tests** for core logic.
- **Use static analysis tools** (SonarQube, PMD, SpotBugs) to detect code smells and vulnerabilities.
- **Refactor regularly** — keep technical debt low.
- **Enforce coding standards** with automated tools (Checkstyle, Spotless).

---

## 11. Documentation
- **Use Javadoc for all public APIs** — include descriptions, parameters, return values, and exceptions.
- **Keep comments up to date** — outdated comments are worse than none.
- **Document assumptions and constraints** clearly.

---

## 12. Avoid Common Pitfalls
- Avoid `==` for object comparison — use `.equals()`.
- Avoid mutable static fields — they introduce hidden state.
- Be cautious with floating-point comparisons — use tolerance checks.
- Remember that `String` is immutable — concatenations in loops can be costly; use `StringBuilder`.

---

**References:**
- [Effective Java](https://learning.oreilly.com/library/view/effective-java-3rd/9780134686097/)
- [Google Java Style Guide](https://google.github.io/styleguide/javaguide.html)
- [CERT Oracle Secure Coding Standard for Java](https://wiki.sei.cmu.edu/confluence/display/java/Java+Coding+Guidelines)
- [Oracle Java Code Conventions](https://www.oracle.com/java/technologies/javase/codeconventions-contents.html)
- [SonarQube Java Rules](https://rules.sonarsource.com/java)
