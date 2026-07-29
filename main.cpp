/**
 * 七种排序算法可视化演示程序（修复版）
 * 修复：去除宽字符警告，使用标准ASCII字符
 * 功能：逐步演示排序过程，柱状图显示，颜色标记，单步/自动模式
 */

#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <string>
#include <windows.h>

using namespace std;

// 颜色常量
const int COLOR_DEFAULT = 7;
const int COLOR_COMPARE = 14;     // 黄色
const int COLOR_SWAP = 12;        // 红色
const int COLOR_SORTED = 10;      // 绿色
const int COLOR_PIVOT = 13;       // 紫色
const int COLOR_MIN = 11;         // 淡青色
const int COLOR_TITLE = 14;       // 标题黄色

int compareCount = 0;
int swapCount = 0;

// 设置光标位置
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// 设置颜色
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void resetColor() {
    setColor(COLOR_DEFAULT);
}

// 打印带颜色的数组（柱状图+数值）- 修复版，使用标准字符
void printArrayVisual(const vector<int>& arr, int highlightIdx1 = -1, int highlightIdx2 = -1,
                       int sortedUntil = -1, int pivotIdx = -1, int minIdx = -1) {
    int n = arr.size();
    if (n == 0) {
        cout << "数组为空" << endl;
        return;
    }

    // 找出最大值
    int maxVal = 1;
    for (int i = 0; i < n; ++i) {
        if (arr[i] > maxVal) maxVal = arr[i];
    }

    int maxHeight = 12;
    if (maxVal > 100) maxHeight = 8;
    if (maxVal > 500) maxHeight = 6;

    // 打印柱状图 - 使用标准ASCII字符
    cout << "+";
    for (int i = 0; i < n; i++) cout << "---";
    cout << "+" << endl;

    for (int h = maxHeight; h >= 1; --h) {
        cout << "|";
        for (int i = 0; i < n; ++i) {
            int barHeight = (arr[i] * maxHeight) / maxVal;
            if (barHeight >= h) {
                if (i == highlightIdx1 || i == highlightIdx2) {
                    setColor(COLOR_SWAP);
                    cout << "##";
                    resetColor();
                } else if (i == pivotIdx) {
                    setColor(COLOR_PIVOT);
                    cout << "##";
                    resetColor();
                } else if (i == minIdx) {
                    setColor(COLOR_MIN);
                    cout << "##";
                    resetColor();
                } else if (sortedUntil != -1 && i <= sortedUntil) {
                    setColor(COLOR_SORTED);
                    cout << "##";
                    resetColor();
                } else {
                    cout << "##";
                }
            } else {
                cout << "  ";
            }
            cout << " ";
        }
        cout << "|" << endl;
    }

    cout << "+";
    for (int i = 0; i < n; i++) cout << "---";
    cout << "+" << endl;

    // 打印数值行
    cout << " ";
    for (int i = 0; i < n; ++i) {
        if (i == highlightIdx1 || i == highlightIdx2) {
            setColor(COLOR_SWAP);
        } else if (i == pivotIdx) {
            setColor(COLOR_PIVOT);
        } else if (i == minIdx) {
            setColor(COLOR_MIN);
        } else if (sortedUntil != -1 && i <= sortedUntil) {
            setColor(COLOR_SORTED);
        } else {
            resetColor();
        }
        cout << setw(3) << arr[i];
        resetColor();
    }
    cout << endl << endl;
}

// 简单打印数组
void printArraySimple(const vector<int>& arr, int highlight1 = -1, int highlight2 = -1) {
    cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        if ((int)i == highlight1 || (int)i == highlight2) {
            setColor(COLOR_COMPARE);
            cout << arr[i];
            resetColor();
        } else {
            cout << arr[i];
        }
        if (i != arr.size() - 1) cout << ", ";
    }
    cout << "]";
}

// 等待用户按键
bool waitForStep(bool autoMode, int speedMs) {
    if (autoMode) {
        Sleep(speedMs);
        return true;
    } else {
        cout << "按回车键继续，输入 a 自动模式，输入 q 退出: ";
        string input;
        getline(cin, input);
        if (input == "a" || input == "A") {
            cout << ">>> 已切换到自动模式！" << endl;
            return false;
        }
        if (input == "q" || input == "Q") {
            return false;
        }
        return true;
    }
}

void resetStats() {
    compareCount = 0;
    swapCount = 0;
}

void showStats() {
    setColor(COLOR_SORTED);
    cout << "[统计] 比较次数: " << compareCount << ", 交换次数: " << swapCount;
    resetColor();
    cout << endl;
}

void showTitle(const string& title, const string& desc) {
    setColor(COLOR_TITLE);
    cout << "\n╔══════════════════════════════════════════════════════════════╗" << endl;
    cout << "║  " << title;
    for (int i = title.length(); i < 44; i++) cout << " ";
    cout << "║" << endl;
    cout << "╚══════════════════════════════════════════════════════════════╝" << endl;
    resetColor();
    cout << desc << endl << endl;
}

// ==================== 1. 冒泡排序 ====================
void bubbleSortVisual(vector<int>& arr, bool autoMode, int speedMs) {
    int n = arr.size();
    resetStats();
    showTitle("冒泡排序 (Bubble Sort)", "原理：重复遍历数组，比较相邻元素，大的元素向后冒泡。");

    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            system("cls");
            cout << "=== 冒泡排序 | 第 " << i+1 << " 轮，第 " << j+1 << " 次比较 ===" << endl;
            cout << "比较位置[" << j << "]=" << arr[j] << " 和 [" << j+1 << "]=" << arr[j+1] << endl;
            printArrayVisual(arr, j, j+1, -1);

            compareCount++;
            if (arr[j] > arr[j+1]) {
                cout << ">>> " << arr[j] << " > " << arr[j+1] << "，交换位置" << endl;
                swap(arr[j], arr[j+1]);
                swapCount++;

                system("cls");
                cout << "=== 交换后 ===" << endl;
                printArrayVisual(arr, j, j+1, -1);
                swapped = true;
            } else {
                cout << ">>> " << arr[j] << " <= " << arr[j+1] << "，无需交换" << endl;
            }

            if (!waitForStep(autoMode, speedMs)) {
                if (autoMode) return;
                string input;
                cout << "继续排序？(y/n): ";
                getline(cin, input);
                if (input != "y" && input != "Y") return;
            }
        }
        if (!swapped) {
            cout << ">>> 本轮无交换，数组已有序！提前结束。" << endl;
            break;
        }
    }

    system("cls");
    cout << "=== 冒泡排序完成 ===" << endl;
    printArrayVisual(arr, -1, -1, n-1);
    showStats();
}

// ==================== 2. 选择排序 ====================
void selectionSortVisual(vector<int>& arr, bool autoMode, int speedMs) {
    int n = arr.size();
    resetStats();
    showTitle("选择排序 (Selection Sort)", "原理：每轮选择最小的元素，放到已排序序列的末尾。");

    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;

        system("cls");
        cout << "=== 选择排序 | 第 " << i+1 << " 轮，在剩余元素中找最小值 ===" << endl;
        cout << "已排序部分(绿色): ";
        for (int k = 0; k < i; ++k) cout << arr[k] << " ";
        cout << endl;
        printArrayVisual(arr, -1, -1, i-1, -1, minIdx);

        for (int j = i + 1; j < n; ++j) {
            system("cls");
            cout << "比较 arr[" << j << "]=" << arr[j] << " 与当前最小值 arr[" << minIdx << "]=" << arr[minIdx] << endl;
            printArrayVisual(arr, j, minIdx, i-1, -1, minIdx);

            compareCount++;
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
                cout << ">>> 发现更小的值 " << arr[minIdx] << "，更新最小值位置" << endl;
                system("cls");
                cout << "=== 更新最小值 ===" << endl;
                printArrayVisual(arr, -1, -1, i-1, -1, minIdx);
            } else {
                cout << ">>> " << arr[j] << " >= " << arr[minIdx] << "，最小值不变" << endl;
            }

            if (!waitForStep(autoMode, speedMs)) {
                if (autoMode) return;
                string input;
                cout << "继续？(y/n): ";
                getline(cin, input);
                if (input != "y" && input != "Y") return;
            }
        }

        if (minIdx != i) {
            system("cls");
            cout << "=== 将最小值 arr[" << minIdx << "]=" << arr[minIdx] << " 交换到位置 " << i << " ===" << endl;
            printArrayVisual(arr, i, minIdx, i-1);
            swap(arr[i], arr[minIdx]);
            swapCount++;

            system("cls");
            cout << "=== 交换后 ===" << endl;
            printArrayVisual(arr, i, minIdx, i);
        }

        if (!waitForStep(autoMode, speedMs)) {
            if (autoMode) return;
            string input;
            cout << "继续？(y/n): ";
            getline(cin, input);
            if (input != "y" && input != "Y") return;
        }
    }

    system("cls");
    cout << "=== 选择排序完成 ===" << endl;
    printArrayVisual(arr, -1, -1, n-1);
    showStats();
}

// ==================== 3. 插入排序 ====================
void insertionSortVisual(vector<int>& arr, bool autoMode, int speedMs) {
    int n = arr.size();
    resetStats();
    showTitle("插入排序 (Insertion Sort)", "原理：将当前元素插入到已排序部分的正确位置。");

    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;

        system("cls");
        cout << "=== 插入排序 | 处理第 " << i << " 个元素: " << key << " ===" << endl;
        cout << "待插入元素(红色): " << key << endl;
        printArrayVisual(arr, i, -1, i-1);

        while (j >= 0 && arr[j] > key) {
            system("cls");
            cout << "比较 " << key << " 和 " << arr[j] << endl;
            printArrayVisual(arr, j, i, i-1);

            compareCount++;
            cout << ">>> " << key << " < " << arr[j] << "，将 " << arr[j] << " 右移" << endl;
            arr[j + 1] = arr[j];
            swapCount++;
            j--;

            system("cls");
            cout << "=== 右移后 ===" << endl;
            printArrayVisual(arr, -1, -1, i);

            if (!waitForStep(autoMode, speedMs)) {
                if (autoMode) return;
                string input;
                cout << "继续？(y/n): ";
                getline(cin, input);
                if (input != "y" && input != "Y") return;
            }
        }

        arr[j + 1] = key;
        system("cls");
        cout << "=== 将 " << key << " 插入到位置 " << j+1 << " ===" << endl;
        printArrayVisual(arr, -1, -1, i);

        if (!waitForStep(autoMode, speedMs)) {
            if (autoMode) return;
            string input;
            cout << "继续？(y/n): ";
            getline(cin, input);
            if (input != "y" && input != "Y") return;
        }
    }

    system("cls");
    cout << "=== 插入排序完成 ===" << endl;
    printArrayVisual(arr, -1, -1, n-1);
    showStats();
}

// ==================== 4. 快速排序 ====================
int partitionVisual(vector<int>& arr, int low, int high, bool autoMode, int speedMs) {
    int pivot = arr[high];
    int i = low - 1;

    cout << "基准值(pivot): " << pivot << " (位置 " << high << ")" << endl;

    for (int j = low; j < high; ++j) {
        system("cls");
        cout << "=== 快速排序分区 | 比较 " << arr[j] << " 和基准 " << pivot << " ===" << endl;
        printArrayVisual(arr, j, high, -1, high);

        compareCount++;
        if (arr[j] <= pivot) {
            i++;
            cout << ">>> " << arr[j] << " <= " << pivot << "，交换位置 " << i << " 和 " << j << endl;
            swap(arr[i], arr[j]);
            swapCount++;

            system("cls");
            cout << "=== 交换后 ===" << endl;
            printArrayVisual(arr, i, j, -1, high);
        } else {
            cout << ">>> " << arr[j] << " > " << pivot << "，无需交换" << endl;
        }

        if (!waitForStep(autoMode, speedMs)) {
            if (autoMode) return -1;
            string input;
            cout << "继续？(y/n): ";
            getline(cin, input);
            if (input != "y" && input != "Y") return -1;
        }
    }

    swap(arr[i + 1], arr[high]);
    swapCount++;
    system("cls");
    cout << "=== 将基准放到正确位置 ===" << endl;
    printArrayVisual(arr, i+1, high, -1);

    return i + 1;
}

void quickSortVisualRec(vector<int>& arr, int low, int high, bool autoMode, int speedMs) {
    if (low < high) {
        int pi = partitionVisual(arr, low, high, autoMode, speedMs);
        if (pi == -1) return;
        quickSortVisualRec(arr, low, pi - 1, autoMode, speedMs);
        quickSortVisualRec(arr, pi + 1, high, autoMode, speedMs);
    }
}

void quickSortVisual(vector<int>& arr, bool autoMode, int speedMs) {
    resetStats();
    showTitle("快速排序 (Quick Sort)", "原理：选择基准，将小于基准的放左边，大于的放右边，递归处理。");
    quickSortVisualRec(arr, 0, arr.size() - 1, autoMode, speedMs);

    system("cls");
    cout << "=== 快速排序完成 ===" << endl;
    printArrayVisual(arr, -1, -1, arr.size()-1);
    showStats();
}

// ==================== 5. 归并排序 ====================
void mergeVisual(vector<int>& arr, int left, int mid, int right, bool autoMode, int speedMs) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);
    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        system("cls");
        cout << "=== 归并排序 | 比较 " << L[i] << " 和 " << R[j] << " ===" << endl;
        cout << "左子数组: ";
        printArraySimple(L);
        cout << "  右子数组: ";
        printArraySimple(R);
        cout << endl;
        printArrayVisual(arr, -1, -1, -1);

        compareCount++;
        if (L[i] <= R[j]) {
            cout << ">>> " << L[i] << " <= " << R[j] << "，取左边元素" << endl;
            arr[k] = L[i];
            i++;
        } else {
            cout << ">>> " << L[i] << " > " << R[j] << "，取右边元素" << endl;
            arr[k] = R[j];
            j++;
        }
        k++;
        swapCount++;

        if (!waitForStep(autoMode, speedMs)) {
            if (autoMode) return;
            string input;
            cout << "继续？(y/n): ";
            getline(cin, input);
            if (input != "y" && input != "Y") return;
        }
    }

    while (i < n1) {
        arr[k] = L[i];
        i++; k++;
        swapCount++;
    }
    while (j < n2) {
        arr[k] = R[j];
        j++; k++;
        swapCount++;
    }
}

void mergeSortVisualRec(vector<int>& arr, int left, int right, bool autoMode, int speedMs) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortVisualRec(arr, left, mid, autoMode, speedMs);
        mergeSortVisualRec(arr, mid + 1, right, autoMode, speedMs);
        mergeVisual(arr, left, mid, right, autoMode, speedMs);
    }
}

void mergeSortVisual(vector<int>& arr, bool autoMode, int speedMs) {
    resetStats();
    showTitle("归并排序 (Merge Sort)", "原理：分治法，先递归分解数组，再合并有序子数组。");
    mergeSortVisualRec(arr, 0, arr.size() - 1, autoMode, speedMs);

    system("cls");
    cout << "=== 归并排序完成 ===" << endl;
    printArrayVisual(arr, -1, -1, arr.size()-1);
    showStats();
}

// ==================== 6. 堆排序 ====================
void heapifyVisual(vector<int>& arr, int n, int i, bool autoMode, int speedMs) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {
        compareCount++;
        if (arr[left] > arr[largest]) largest = left;
    }
    if (right < n) {
        compareCount++;
        if (arr[right] > arr[largest]) largest = right;
    }

    if (largest != i) {
        system("cls");
        cout << "=== 堆排序 | 堆化：交换位置 " << i << " 和 " << largest << " ===" << endl;
        printArrayVisual(arr, i, largest);
        swap(arr[i], arr[largest]);
        swapCount++;

        if (!waitForStep(autoMode, speedMs)) {
            if (autoMode) return;
            string input;
            cout << "继续？(y/n): ";
            getline(cin, input);
            if (input != "y" && input != "Y") return;
        }
        heapifyVisual(arr, n, largest, autoMode, speedMs);
    }
}

void heapSortVisual(vector<int>& arr, bool autoMode, int speedMs) {
    int n = arr.size();
    resetStats();
    showTitle("堆排序 (Heap Sort)", "原理：构建最大堆，反复取出堆顶元素。");

    for (int i = n / 2 - 1; i >= 0; --i) {
        heapifyVisual(arr, n, i, autoMode, speedMs);
    }

    for (int i = n - 1; i > 0; --i) {
        system("cls");
        cout << "=== 堆排序 | 将堆顶 " << arr[0] << " 移到末尾 ===" << endl;
        printArrayVisual(arr, 0, i);
        swap(arr[0], arr[i]);
        swapCount++;

        if (!waitForStep(autoMode, speedMs)) {
            if (autoMode) return;
            string input;
            cout << "继续？(y/n): ";
            getline(cin, input);
            if (input != "y" && input != "Y") return;
        }
        heapifyVisual(arr, i, 0, autoMode, speedMs);
    }

    system("cls");
    cout << "=== 堆排序完成 ===" << endl;
    printArrayVisual(arr, -1, -1, n-1);
    showStats();
}

// ==================== 主菜单 ====================
void showMainMenu() {
    setColor(COLOR_TITLE);
    cout << "\n";
    cout << "╔══════════════════════════════════════════════════════════════╗\n";
    cout << "║              ★ 七种排序算法可视化演示程序 ★                  ║\n";
    cout << "╠══════════════════════════════════════════════════════════════╣\n";
    cout << "║  1. 生成随机数组                                             ║\n";
    cout << "║  2. 手动输入数组                                             ║\n";
    cout << "║  3. 查看当前数组                                             ║\n";
    cout << "╠══════════════════════════════════════════════════════════════╣\n";
    cout << "║  4. 冒泡排序 (Bubble Sort)                                   ║\n";
    cout << "║  5. 选择排序 (Selection Sort)                                ║\n";
    cout << "║  6. 插入排序 (Insertion Sort)                                ║\n";
    cout << "║  7. 快速排序 (Quick Sort)                                    ║\n";
    cout << "║  8. 归并排序 (Merge Sort)                                    ║\n";
    cout << "║  9. 堆排序   (Heap Sort)                                     ║\n";
    cout << "╠══════════════════════════════════════════════════════════════╣\n";
    cout << "║  0. 退出程序                                                 ║\n";
    cout << "╚══════════════════════════════════════════════════════════════╝\n";
    resetColor();
    cout << "请选择操作: ";
}

void showModeMenu() {
    cout << "\n【演示模式】" << endl;
    cout << "  1. 单步模式 - 按回车逐步执行（学习模式）" << endl;
    cout << "  2. 自动模式 - 自动连续演示（展示模式）" << endl;
    cout << "请选择: ";
}

// 打印漂亮的标题
void printBanner() {
    setColor(COLOR_TITLE);
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════════════════════════╗\n";
    cout << "  ║                                                              ║\n";
    cout << "  ║     SSSSS   OOO   RRRR   TTTTT                               ║\n";
    cout << "  ║    S       O   O  R   R    T                                 ║\n";
    cout << "  ║    SSSSS   O   O  RRRR     T                                 ║\n";
    cout << "  ║        S   O   O  R  R     T                                 ║\n";
    cout << "  ║    SSSSS   OOO   R   R     T                                 ║\n";
    cout << "  ║                                                              ║\n";
    cout << "  ║              排序算法可视化演示程序                          ║\n";
    cout << "  ║                     v2.1                                     ║\n";
    cout << "  ╚══════════════════════════════════════════════════════════════╝\n";
    resetColor();
}

int main() {
    system("title 七种排序算法可视化演示程序");
    system("color 0F");

    srand((unsigned int)time(NULL));
    vector<int> original;
    int choice;

    printBanner();

    do {
        showMainMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                int n;
                cout << "请输入数组大小 (5-20，推荐10以内以便清晰观看): ";
                cin >> n;
                if (n < 3) n = 6;
                if (n > 20) n = 20;
                original.clear();
                for (int i = 0; i < n; ++i) {
                    original.push_back(rand() % 80 + 10);
                }
                system("cls");
                setColor(COLOR_SORTED);
                cout << ">>> 随机数组已生成！" << endl;
                resetColor();
                printArrayVisual(original);
                break;
            }
            case 2: {
                int n;
                cout << "请输入数组大小 (3-15): ";
                cin >> n;
                if (n < 3) n = 5;
                if (n > 15) n = 15;
                original.clear();
                cout << "请输入 " << n << " 个整数（用空格分隔）: ";
                for (int i = 0; i < n; ++i) {
                    int val;
                    cin >> val;
                    original.push_back(val);
                }
                system("cls");
                setColor(COLOR_SORTED);
                cout << ">>> 数组已录入！" << endl;
                resetColor();
                printArrayVisual(original);
                break;
            }
            case 3:
                system("cls");
                if (original.empty()) {
                    setColor(COLOR_SWAP);
                    cout << ">>> 数组为空，请先生成或输入数据！" << endl;
                    resetColor();
                } else {
                    cout << "=== 当前原始数组 ===" << endl;
                    printArrayVisual(original);
                }
                break;
            case 4: case 5: case 6: case 7: case 8: case 9: {
                if (original.empty()) {
                    setColor(COLOR_SWAP);
                    cout << ">>> 数组为空，请先生成或输入数据！" << endl;
                    resetColor();
                    break;
                }

                showModeMenu();
                int mode;
                cin >> mode;
                cin.ignore();
                bool autoMode = (mode == 2);
                int speedMs = 500;

                if (autoMode) {
                    cout << "请设置演示速度（毫秒/步，范围200-1000）: ";
                    cin >> speedMs;
                    cin.ignore();
                    if (speedMs < 200) speedMs = 300;
                    if (speedMs > 1000) speedMs = 600;
                    cout << ">>> 自动模式启动，速度 " << speedMs << "ms/步" << endl;
                    cout << ">>> 3秒后开始演示..." << endl;
                    Sleep(3000);
                } else {
                    cout << ">>> 单步模式启动，按回车键执行下一步..." << endl;
                    cin.get();
                }

                vector<int> working = original;

                switch (choice) {
                    case 4: bubbleSortVisual(working, autoMode, speedMs); break;
                    case 5: selectionSortVisual(working, autoMode, speedMs); break;
                    case 6: insertionSortVisual(working, autoMode, speedMs); break;
                    case 7: quickSortVisual(working, autoMode, speedMs); break;
                    case 8: mergeSortVisual(working, autoMode, speedMs); break;
                    case 9: heapSortVisual(working, autoMode, speedMs); break;
                }

                cout << "\n按回车键返回主菜单...";
                cin.get();
                system("cls");
                break;
            }
            case 0:
                setColor(COLOR_SORTED);
                cout << "\n感谢使用排序算法可视化演示程序！再见！" << endl;
                resetColor();
                break;
            default:
                setColor(COLOR_SWAP);
                cout << "无效选项，请重新选择！" << endl;
                resetColor();
                Sleep(1000);
                system("cls");
        }
    } while (choice != 0);

    return 0;
}
