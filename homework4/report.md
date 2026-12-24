# 41443142

作業四

## 解題說明

1. 先宣告題目提供的類別，然後完善類別(找之前寫過部分)
2. 完成基礎類別後，開始完善功能，從題目提供的 a 做到 i
	- operator>>:
		> 先清空舊資料，讀取項數 n，接著跑 n 次迴圈讀取 coef 與 exp，只要係數不為 0 就插入串列
	- operator<<：
  		> 先走訪一圈計算總共有幾項，先輸出 count，再依序輸出每一項的 coef 與 exp
	- 複製建構子 Polynomial(const Polynomial<T>& a)：
		> 逐一走訪 a.poly，將每一項複製並 InsertBack 到新物件的 poly 中
  	- 指派運算子 operator=：
     	> 先檢查 if (this != &a)，防止自我指派時誤刪自己
      	> 呼叫 poly.Clear() 把自己原本的節點歸還給 av
    	> 逐項複製 a 的內容進來，最後回傳 *this
	- 解構子 ~CircularChain() / ~Polynomial()：
		> 先呼叫 Clear() 回收所有資料節點，再呼叫 RetNode(header) 把標頭節點本身也歸還給 av
  	- 加法 operator+：
  	  	> 使用雙指標概念，同時從兩多項式開頭往後比對，最後兩個 while 迴圈負責把還沒走完的那一條多項式的剩餘項全部補進結果中
	- 減法 operator-：
		> 跟邏輯跟加法一樣，差別在於同指數時係數相減，以及單獨出現 itB 的項目時要加上負號
  	- 乘法 operator*：
     	> 採用雙層迴圈，係數相乘指數相加，存成暫存多項式 temp，再利用寫好的 result = result + temp 自動合併同類項
   	- Evaluate(float x)：
   		> 簡單來說就是代數進去算答案
3. 使用 static 宣告 av ，讓程式裡所有多項式物件共用同一條可用空間串列
4. 寫取得節點 GetNode() 取代直接寫 new
5. 寫歸還單一節點 RetNode() 取代直接寫 delete
6. 整條環狀串列回收 Clear():
   - 當執行 operator= 清空舊資料、或是物件離開作用域觸發 ~Polynomial() 解構子時，都會自動呼叫 Clear() 與 RetNode(header)，把所有節點完整歸還進 av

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
    cout << "輸入 P1: ";
    cin >> p1;
    cout << "輸入 P2: ";
    cin >> p2;

    cout << "P1 + P2 = " << (p1 + p2) << endl;
    cout << "P1 - P2 = " << (p1 - p2) << endl;
    cout << "P1 * P2 = " << (p1 * p2) << endl;
    cout << "P1(2.0) = " << p1.Evaluate(2.0f) << endl;
	return 0;
}
```

## 效能分析

### 1. GetNode() / RetNode()

1. 時間複雜度: $O(1)$
- 兩者都只對靜態指標 av 的最前端做單一次指標讀取與重新指向，沒有任何迴圈，因此無論串列多長都只需常數時間

2. 空間複雜度: $O(1)$
- 函式內只使用一個區域指標變數 x，不需要額外的陣列或動態記憶體

### 2. CircularChain::Clear()

1. 時間複雜度: $O(m)$
- 雖然利用可用空間串列 av 可以把整條串列一次接過去、不用逐一刪除，但因為 CircularChain 只有紀錄頭指標 header 而沒有紀錄尾指標 last，程式必須先用 while (last->link != header) 從頭走到尾，找到最後一個節點，才能執行串接，因此時間為 $O(m)$

2. 空間複雜度: $O(1)$
- 僅使用一個暫存指標 last 協助走訪，不佔用額外空間

### 3. CircularChain::InsertBack()

1. 時間複雜度: $O(m)$
- 每次要在尾端插入新節點時，都必須從 header 開始走過目前串列中的全部 m 個節點才能找到尾巴，因此單次插入的時間複雜度與當前串列長度成正比，為 $O(m)$

2. 空間複雜度: $O(1)$
- 每次只配置 1 個新節點 newNode 與 1 個走訪指標 last，屬於常數級別的單次配置

### 4. operator>>

1. 時間複雜度: $O(m^2)$
- 迴圈共讀取 m 個非零項，第 m 次走 m-1，總步數 $m(m-1)/2$ ，故時間複雜度為 $O(m^2)$

2. 空間複雜度: $O(m)$
- 輸入 m 個非零項會在記憶體中建立 m 個節點來存放該多項式

### 5. operator<<

1. 時間複雜度: $O(m)$
- 程式先用第一個 for 迴圈走訪 m 個節點計算總項數 count，再用第二個 for 迴圈走訪 m 個節點印出係數與指數。總共走訪 2m 次，常數係數省略後為 $O(m)$

2. 空間複雜度: $O(1)$
- 僅宣告一個整數變數 count 與迭代器 it，不需額外記憶體

### 6. 複製建構子 Polynomial(const Polynomial&) 與指派運算子 operator=

1. 時間複雜度: $O(m^2)$
- 兩者都需要用迴圈走訪來源多項式的 m 個節點，並逐一呼叫 InsertBack 插入新串列，同理，連續 m 次 $O(k)$ 的尾端插入加總起來為 $O(m^2)$

2. 空間複雜度: $O(m)$
- 因為是深層複製，必須為新多項式完整配置一份獨立的 m 個節點

### 7. 解構子 ~Polynomial()

1. 時間複雜度: $O(m)$
- 物件銷毀時會自動觸發成員 poly 的解構子 ~CircularChain()，裡面先呼叫 Clear() 走訪 m 個節點找尾巴 $O(m)$，再呼叫 RetNode(header) 歸還標頭節點 $O(1)$，總時間為 $O(m)$

2. 空間複雜度: $O(1)$
- 僅釋放／回收既有節點，不配置任何額外空間

### 8. operator+ (加法) 與 operator- (減法)

1. 時間複雜度: $O((m + n)^2)$
- 使用雙指標 itA 與 itB 同步比對兩個多項式的過程本身只需要 $O(m + n)$ 次比較，但因為每決定一項結果就呼叫一次，若結果多項式有 k 項，會花費 $O((m + n)^2)$時間

2. 空間複雜度: $O(m + n)$
- 運算結果必須建立並回傳一個全新的多項式物件 c，最壞情況下會配置 $m + n$ 個新節點

### 9. operator* (乘法)

1. 時間複雜度: $O(m^2 n + m n^2)$
- 外層迴圈對 A 的每一項執行以下步驟：
		1. 內層迴圈乘遍 B 的 n 項並建立 temp，花費 $O(n^2)$ 時間
  		2. 執行 result = result + temp：第 i 輪時 result 長度約為 $i \cdot n$， temp 長度為 n，兩者相加以及指派運算子釋放舊 result 的時間約為 $O((i \cdot n + n)^2)$
- 將 m 輪加總起來，受限於 InsertBack 與重複指派合併，整體時間複雜度為多項式高次方等級，平均約 $O(m^2 n + m n^2)$
2. 空間複雜度: $O(m n)$
- 儲存最終乘積 result 所需的節點數，當 A 的 m 項與 B 的 n 項兩兩相乘後指數全都不重複時，最多需要 $m x n$ 個節點

### 10. Evaluate(float x) (代入求值)

1. 時間複雜度: $O(m \log E)$ 或 $O(m)$
- 迴圈走訪全部 m 個節點，每次呼叫標準函式庫的 pow(x, it->exp) 若底層採用快速冪演算法計算次方，單次耗時為 $O(\log E)$（ E 為最大指數），總時間為 $O(m \log E)$ ，若在現代 CPU 上直接使用硬體浮點運算指令近似常數時間完成，則可視為 $O(m)$
2. 空間複雜度: $O(1)$
- 只使用一個 float sum 變數累加計算結果與一個迭代器 it，不需額外記憶體

## 測試與驗證

### 測試案例

| 測試項目          | 輸入 P1       | 輸入 P2        | 預期結果                                                                             | 驗證重點                           |
|------------------|---------------|---------------|--------------------------------------------------------------------------------------|-----------------------------------|
| 1. 零多項式       | 0             | 0             | + : 0               - : 0                 * : 0                          P1(2) : 0   | 空環狀串列邊界條件                 |
| 2. 零係數過濾     | 3 0 5 4 2 0 1 | 2 3 2 0 0     | + : 1 7 2           - : 1 1 2             * : 1 12 4                     P1(2) : 16  | 輸入時自動剔除係數為 0 的項         |
| 3. 同類項抵銷     | 2 5 3 -2 1    | 2 -5 3 2 1    | + : 0               - : 2 10 3 -4 1       * : 3 -25 6 20 4 -4 2          P1(2) : 36  | 加減相消為 0 時不留空節點           |
| 4. 預設綜合       | 3 2 4 3 2 1 0 | 2 1 2 -5 0    | + : 3 2 4 4 2 -4 0  - : 3 2 4 2 2 6 0     * : 4 2 6 -7 4 -14 2 -5 0      P1(2) : 45  | 指數交錯合併、負數與代入求值        |
| 5. 乘法交叉項     | 2 1 1 1 0     | 2 1 1 -1 0    | + : 1 2 1           - : 1 2 0             * : 2 1 2 -1 0                 P1(2) : 3   | $(x+1)(x-1)$ 展開後同類項合併      |
| 6. 負指數運算     | 2 4 2 8 -1    | 2 1 1 2 -1    | + : 3 4 2 1 1 10 -1 - : 3 4 2 -1 1 6 -1   * : 4 4 3 8 1 8 0 16 -2        P1(2) : 20  | 負指數遞減排序與浮點數次方求值      |
| 7. 連續記憶體回收 | 3 3 5 2 3 1 1 | 3 3 5 2 3 1 1 | + : 3 6 5 4 3 2 1   - : 0                 * : 5 9 10 12 8 10 6 4 4 1 2   P1(2) : 114 | 連續執行時 Clear() 與 av 回收正確性 |


### 編譯與執行指令

```shell
g++ -O2 資料結構h3.cpp -o 資料結構h3.exe
.\資料結構h3.exe
輸入 P1: 3 2 4 3 2 1 0
輸入 P2: 2 1 2 -5 0
P1 + P2 = 3 2 4 4 2 -4 0
P1 - P2 = 3 2 4 2 2 6 0
P1 * P2 = 4 2 6 -7 4 -14 2 -5 0
P1(2.0) = 45
```

## 申論及開發報告

這次作業主要在完善程式功能與完善類別，很多的程式片段都可以從之前的作業或深碗練習中找到，課本應該也有一些，但是難就難在要把它組合成一個完整的程式，這非常的耗時間，也非常消耗精力，我認為整體來說對我是相當有難度的挑戰

