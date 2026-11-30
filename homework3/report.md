# 41443142

作業三

## 解題說明

### 第一題：Ackermann 函數

需要用遞迴與非遞迴兩種方式來解決問題
輸入整數m和n

函式A:遞迴版Ackermann
輸入條件三個:

1. m==0時,回傳n+1
2. n==0時,回傳函式A,並設m=m-1,n=1
3. 其他狀況時,回傳函式A,並設m=m-1,n=A(m,n-1)

經過計算後,回傳函式A值

函式B:非遞迴版Ackermann

1. 使用動態記憶體配置,設定top=-1
2. 用push_stack推入初始m
3. 如果top>=0,推出top數值判斷與計算
4. 如果m==0,n+1
5. 否則判斷n==0,n=1
6. 其他則判斷推入數值m-1,再推入數值m,最後n-1
7. 清空堆疊函式最後回傳數值n

使用自製堆疊函式push_stack和pop_stack達成
- push_stack使用動態擴容避免動態記憶體空間用完,同時可以將數值推入堆疊的top
- pop_stack推出數值並回傳給函式B

### 第二題:冪集合

輸入字串a,並交由powerset函式來計算與印出

設定函式Powerset:

1. 設定初始選定值index==0,選定組合為""
2. 再來開啟第一步,執行選與不選的遞迴
3. 執行遞迴同時,將選完的組合存入字串current
4. 如果選取值index==a的長度,印出( ,進入迴圈執行印出選定組合,在印出)
5. 最後迴傳答案

		- 例如:輸入字串a,b,c
   			不選a不選b不選c,答案印出()
   			不選a不選b選c,答案印出(c)
   			不選a選b不選c,答案印出(b)
   			不選a選b選c,答案印出(b,c)
   			選a不選b不選c,答案印出(a)
   			以此類推直到印出所有答案

## 程式實作

以下為第一題程式碼：

```cpp
#include <iostream>
#include <cmath>

using namespace std;

template <class T> class Chain;
template <class T> class CircularChain;
template <class T> class ChainIterator;

template <class T>
class ChainNode
{
    friend class Chain<T>;
    friend class CircularChain<T>;
    friend class ChainIterator<T>;
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode() : link(nullptr) {}
    ChainNode(const T& element, ChainNode<T>* next = nullptr):data(element), link(next) {}
};
template <class T>
class ChainIterator
{
private:
    ChainNode<T>* current;
public:
    ChainIterator(ChainNode<T>* startNode = nullptr) : current(startNode) {}
    T& operator*() const { return current->data; }
    T* operator->() const { return &(current->data); }
    ChainIterator<T>& operator++()
    {
        current = current->link;
        return *this;
    }
    ChainIterator<T> operator++(int)
    {
        ChainIterator<T> old = *this;
        current = current->link;
        return old;
    }

    bool operator!=(const ChainIterator<T>& right) const
    {
        return current != right.current;
    }

    bool operator==(const ChainIterator<T>& right) const
    {
        return current == right.current;
    }
};
template <class T>
class Chain
{
protected:
    ChainNode<T>* first;
    static ChainNode<T>* av;

public:
    typedef ChainIterator<T> iterator;

    Chain() : first(nullptr) {}
    virtual ~Chain()
    {
        while (first != nullptr)
        {
            ChainNode<T>* next = first->link;
            RetNode(first);
            first = next;
        }
    }
    static ChainNode<T>* GetNode()
    {
        ChainNode<T>* x;
        if (av != nullptr)
        {
            x = av;
            av = av->link;
        }
        else
        {
            x = new ChainNode<T>();
        }
        return x;
    }
    static void RetNode(ChainNode<T>*& x)
    {
        if (x != nullptr)
        {
            x->link = av;
            av = x;
            x = nullptr;
        }
    }

    iterator Begin() const { return iterator(first); }
    iterator End() const { return iterator(nullptr); }
};
template <class T>
ChainNode<T>* Chain<T>::av = nullptr;
template <class T>
class CircularChain : public Chain<T>
{
protected:
    ChainNode<T>* header;
public:
    typedef ChainIterator<T> iterator;

    CircularChain()
    {
        header = Chain<T>::GetNode();
        header->link = header;
    }

    ~CircularChain() override
    {
        Clear();
        Chain<T>::RetNode(header);
    }
    void Clear() {
        if (header->link != header) {
            ChainNode<T>* last = header->link;
            while (last->link != header) {
                last = last->link;
            }
            last->link = Chain<T>::av;
            Chain<T>::av = header->link;
            header->link = header;
        }
    }
    void InsertBack(const T& element) {
        ChainNode<T>* newNode = Chain<T>::GetNode();
        newNode->data = element;

        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        newNode->link = header;
        last->link = newNode;
    }

    iterator Begin() const { return iterator(header->link); }
    iterator End() const { return iterator(header); }
};
template <class T>
struct Term {
    T coef;
    int exp;
    Term(T c = 0, int e = 0) : coef(c), exp(e) {}
};

template <class T = int>
class Polynomial {
private:
    CircularChain<Term<T>> poly;

public:
    Polynomial() {}
    Polynomial(const Polynomial<T>& a) {
        for (typename CircularChain<Term<T>>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            poly.InsertBack(*it);
        }
    }
    ~Polynomial() {}
    const Polynomial<T>& operator=(const Polynomial<T>& a) {
        if (this != &a) {
            poly.Clear();
            for (typename CircularChain<Term<T>>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
                poly.InsertBack(*it);
            }
        }
        return *this;
    }
    Polynomial<T> operator+(const Polynomial<T>& b) const {
        Polynomial<T> c;
        auto itA = poly.Begin();
        auto itB = b.poly.Begin();

        while (itA != poly.End() && itB != b.poly.End()) {
            if (itA->exp == itB->exp) {
                T sum = itA->coef + itB->coef;
                if (sum != 0) {
                    c.poly.InsertBack(Term<T>(sum, itA->exp));
                }
                ++itA;
                ++itB;
            }
            else if (itA->exp > itB->exp) {
                c.poly.InsertBack(*itA);
                ++itA;
            }
            else {
                c.poly.InsertBack(*itB);
                ++itB;
            }
        }
        while (itA != poly.End()) {
            c.poly.InsertBack(*itA);
            ++itA;
        }
        while (itB != b.poly.End()) {
            c.poly.InsertBack(*itB);
            ++itB;
        }
        return c;
    }
    Polynomial<T> operator-(const Polynomial<T>& b) const {
        Polynomial<T> c;
        auto itA = poly.Begin();
        auto itB = b.poly.Begin();

        while (itA != poly.End() && itB != b.poly.End()) {
            if (itA->exp == itB->exp) {
                T diff = itA->coef - itB->coef;
                if (diff != 0) {
                    c.poly.InsertBack(Term<T>(diff, itA->exp));
                }
                ++itA;
                ++itB;
            }
            else if (itA->exp > itB->exp) {
                c.poly.InsertBack(*itA);
                ++itA;
            }
            else {
                c.poly.InsertBack(Term<T>(-(itB->coef), itB->exp));
                ++itB;
            }
        }
        while (itA != poly.End()) {
            c.poly.InsertBack(*itA);
            ++itA;
        }
        while (itB != b.poly.End()) {
            c.poly.InsertBack(Term<T>(-(itB->coef), itB->exp));
            ++itB;
        }
        return c;
    }
    Polynomial<T> operator*(const Polynomial<T>& b) const {
        Polynomial<T> result;
        for (auto itA = poly.Begin(); itA != poly.End(); ++itA) {
            Polynomial<T> temp;
            for (auto itB = b.poly.Begin(); itB != b.poly.End(); ++itB) {
                T prodCoef = itA->coef * itB->coef;
                int prodExp = itA->exp + itB->exp;
                if (prodCoef != 0) {
                    temp.poly.InsertBack(Term<T>(prodCoef, prodExp));
                }
            }
            result = result + temp;
        }
        return result;
    }
    float Evaluate(float x) const {
        float sum = 0.0f;
        for (auto it = poly.Begin(); it != poly.End(); ++it) {
            sum += it->coef * pow(x, it->exp);
        }
        return sum;
    }
    friend istream& operator>>(istream& is, Polynomial<T>& x) {
        x.poly.Clear();
        int n;
        if (!(is >> n)) return is;
        for (int i = 0; i < n; ++i) {
            T coef;
            int exp;
            is >> coef >> exp;
            if (coef != 0) {
                x.poly.InsertBack(Term<T>(coef, exp));
            }
        }
        return is;
    }
    friend ostream& operator<<(ostream& os, const Polynomial<T>& x) {
        int count = 0;
        for (auto it = x.poly.Begin(); it != x.poly.End(); ++it) {
            count++;
        }
        os << count;
        for (auto it = x.poly.Begin(); it != x.poly.End(); ++it) {
            os << " " << it->coef << " " << it->exp;
        }
        return os;
    }
};
int main()
{
    Polynomial<int> p1, p2;
    cout << "輸入 P1 (例如 3 2 4 3 2 1 0): ";
    cin >> p1;
    cout << "輸入 P2 (例如 2 1 2 -5 0): ";
    cin >> p2;

    cout << "P1 + P2 = " << (p1 + p2) << endl;
    cout << "P1 - P2 = " << (p1 - p2) << endl;
    cout << "P1 * P2 = " << (p1 * p2) << endl;
    cout << "P1(2.0) = " << p1.Evaluate(2.0f) << endl;
	return 0;
}
```

## 效能分析

### 第一題

1. 時間複雜度:

	整體時間複雜度： $O(A(m, n))$

	詳細分析：每次執行遞迴呼叫或執行 B 的 while 迴圈次數，會與最終計算出來的結果數值 $A(m, n)$ 成正比。

	隨 $m$ 值的變化，時間複雜度呈階梯式暴增：

		 $m = 0$ ： $O(1)$ ，直接回傳 $n+1$ 。
		 $m = 1$ ： $O(n)$ ，結果為 $n+2$ 。
		 $m = 2$ ： $O(n)$ ，結果為 $2n+3$ 。
		 $m = 3$ ： $O(2^n)$ ，呈指數級（Exponential）成長。
		 $m = 4$ ： $O(2^{2^{\cdot^{\cdot^2}}})$（高度為 $n+3$ 的 2 的塔），呈超指數級（Hyper-exponential）成長。

2. 空間複雜度:

	整體空間複雜度： $O(A(m, n))$

	詳細分析：

	遞迴版 A(m, n)：

		佔用記憶體：系統呼叫堆疊（Call Stack）。
		空間大小：取決於最大遞迴深度。當 $m=3, n \ge 11$ 或 $m \ge 4$ 時，遞迴深度超過 Stack 限制，會發生 Stack Overflow。

	非遞迴版 B(m, n)：

		佔用記憶體：系統堆積區（Heap Memory，經由 new int[capacity] 配置）。
		空間大小：取決於自訂 Stack 中元素數量的最大值。雖然突破了 Call Stack 的大小限制，但在 $m \ge 4$ 時，Stack 佔用的 Heap 記憶體會暴增至數 GB 甚至數 TB，最終引發 Out of Memory（記憶體耗盡）。

### 第二題

1. 時間複雜度:
   整體時間複雜度： $O(n \cdot 2^n)$ (其中 $n$ 為字串長度 a.length())
   
   詳細分析：
   
   1. 遞迴樹節點數：

      		- 對於長度為 $n$ 的字串，每個字元都有「選」與「不選」兩種分支，形成的二元決策樹共有 $2^n$ 個葉子節點（即 $2^n$ 個子集合）。
   2. 單一節點開銷：

			- 在到達葉子節點（index == a.length()）時，印出長度為 $\vert{}current\vert{}$ 的字串需花費$O(\vert{}current\vert{})$ 的時間，平均開銷為 $O(n)$。
			- 在非葉子節點時，執行 current + a[index] 會建立新的 std::string 物件並複製內容，開銷同樣為 $O(n)$。
   3. 總時間複雜度為樹的總節點數乘以單次操作成本：$O(2^n) \times O(n) = O(n \cdot 2^n)$。

3. 空間複雜度:
   整體空間複雜度：$O(n^2)$(若不考慮隱式複製優化為 $O(n^2)$；若僅算最大遞迴深度為 $O(n)$)
   
   詳細分析：
   
   1. Call Stack 深度：遞迴樹的最大深度為 $n + 1$（從 index = 0 到 index = n），因此系統 Call Stack 空間為 $O(n)$。
   2. 記憶體複製開銷：

      		- 由於參數採值傳遞（Pass-by-value） string current，每次遞迴呼叫都會複製一份字串。
      		- 在最深的 Stack 層級中，同時存在於 Stack 上的字串長度總和約為 $1 + 2 + \dots + n = O(n^2)$。
   3. 與回溯法 (Backtracking) 對比：若改用 引用傳遞（Pass-by-reference）string& current + push_back/pop_back，空間複雜度可最佳化至 $O(n)$。

## 測試與驗證

### 測試案例

#### 第一題

| M | N | 理論計算公式 / 過程         | 理論正確值  | 測試重點                       |
|---|---|---------------------------|------------|--------------------------------|
| 0 | 0 | $0 + 1$                   | 1          | 基本終止條件 (Base Case)        |
| 0 | 5 | $5 + 1$                   | 6          | $m=0$ 的一般情況                |
| 1 | 0 | $A(0, 1) = 1 + 1$         | 2          | $n=0$ 觸發 $A(m-1, 1)$ 的邊界   |
| 1 | 3 | $n + 2 = 3 + 2$           | 5          | 線性成長階段                    |
| 2 | 2 | $2 \times 2 + 3$          | 7          | 線性成長階段                    |
| 3 | 1 | $2^{(1+3)} - 3 = 16 - 3$  | 13         | 指數成長開端                    |
| 3 | 4 | $2^{(4+3)} - 3 = 128 - 3$ | 125        | 數字開始膨脹、Stack 開始動態擴容 |

#### 第二題

| 測試字串 a | 長度 n | 理論子集合數 ($2^n$) | 預期輸出結果                                   | 測試重點           |
|-----------|--------|---------------------|-----------------------------------------------|-------------------|
| a         | 1      | $2^1 = 2$           | () (a)                                        | 單一字元邊界測試   |
| ab        | 2      | $2^2 = 4$           | () (b) (a) (a, b)                             | 一般基本組合       |
| abc       | 3      | $2^3 = 8$           | () (c) (b) (b, c) (a) (a, c) (a, b) (a, b, c) | 標準三元素組合測試  |

### 編譯與執行指令

#### 第一題

```shell
g++ -O2 資料結構h1-1.cpp -o 資料結構h1-1.exe
.\資料結構h1-1.exe
3 4
125
125
```

#### 第二題

```shell
g++ -std=c++11 -O2 "資料結構h1-2.cpp" -o 資料結構h1-2.exe
.\資料結構h1-2.exe
a b c
()
(c)
(b)
(b,c)
(a)
(a,c)
(a,b)
(a,b,c)
```

## 申論及開發報告

第一題主要來說就是就是寫遞迴與非遞迴的兩種辦法,透過題目給的公式可以解決遞迴的方法,非遞迴的方式則是由堆疊來執行,因為規定限制沒法直接使用堆疊,所以只能自製堆疊,當然還得記得堆疊先進後出的順序

第二題主要是使用遞迴運算,一個一個慢慢搜出來的,先從都不選開始,第一步先選最後一個,類似樹狀結構,分枝是選與不選,然後一直選到到全部都選在結束印出

