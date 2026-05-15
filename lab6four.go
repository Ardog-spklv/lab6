package main

import "fmt"

// Создание целевого паттерна (рамка)
func createTargetPattern(N, M, borderValue int) [][]int {
    target := make([][]int, N)
    for i := 0; i < N; i++ {
        target[i] = make([]int, M)
        for j := 0; j < M; j++ {
            if i == 0 || i == N-1 || j == 0 || j == M-1 {
                target[i][j] = borderValue
            } else {
                target[i][j] = 1 - borderValue
            }
        }
    }
    return target
}

// Подсчёт количества отличающихся клеток
func countDifferences(board, target [][]int) int {
    N := len(board)
    M := len(board[0])
    diff := 0
    for i := 0; i < N; i++ {
        for j := 0; j < M; j++ {
            if board[i][j] != target[i][j] {
                diff++
            }
        }
    }
    return diff
}

// Вывод доски
func printBoard(board [][]int, name string) {
    fmt.Println(name + ":")
    for i := 0; i < len(board); i++ {
        for j := 0; j < len(board[0]); j++ {
            fmt.Printf("%d ", board[i][j])
        }
        fmt.Println()
    }
}

// Функция для нахождения минимума
func min(a, b int) int {
    if a < b {
        return a
    }
    return b
}

func main() {
    var N, M int
    fmt.Print("Введите размеры доски N и M: ")
    fmt.Scan(&N, &M)

    board := make([][]int, N)
    fmt.Printf("Введите начальную доску (%dx%d, 0 - орёл, 1 - решка):\n", N, M)
    for i := 0; i < N; i++ {
        board[i] = make([]int, M)
        for j := 0; j < M; j++ {
            fmt.Scan(&board[i][j])
        }
    }

    // Два возможных паттерна
    pattern0 := createTargetPattern(N, M, 0) // граница = 0, внутри = 1
    pattern1 := createTargetPattern(N, M, 1) // граница = 1, внутри = 0

    fmt.Println()
    printBoard(pattern0, "Целевой паттерн (граница=0, внутри=1)")
    fmt.Println()
    printBoard(pattern1, "Целевой паттерн (граница=1, внутри=0)")

    diff0 := countDifferences(board, pattern0)
    diff1 := countDifferences(board, pattern1)

    fmt.Println("\n========================================")
    fmt.Println("РЕЗУЛЬТАТ:")
    fmt.Println("========================================")
    fmt.Printf("Количество отличающихся клеток для паттерна A: %d\n", diff0)
    fmt.Printf("Количество отличающихся клеток для паттерна B: %d\n", diff1)

    // Проверка на чётность и вычисление ходов
    possible0 := diff0%2 == 0
    possible1 := diff1%2 == 0

    fmt.Println()
    if possible0 && possible1 {
        moves := min(diff0, diff1) / 2
        fmt.Printf("Минимальное количество ходов: %d\n", moves)
    } else if possible0 {
        fmt.Printf("Минимальное количество ходов: %d\n", diff0/2)
    } else if possible1 {
        fmt.Printf("Минимальное количество ходов: %d\n", diff1/2)
    } else {
        fmt.Println("РЕШЕНИЯ НЕ СУЩЕСТВУЕТ!")
    }
    fmt.Println("========================================")
}
