# 41443142

作業四

## 解題說明

1. Matrix(const Matrix& a)
	- 先準備一份暫存的空維度資訊
	- 建一個新物件標頭節點headnode,然後headnode的下一項指回開頭
	- 復用operator=把a的所有非0節點複製到新物件裡
2. clear()
	- 假如headnode!=0,直接回傳
	- 建一個叫cur的陣列,如果cur!=headnode,代表環狀鏈結串列未回到開頭,就一個一個往右刪除
	- 等空了刪除headnode,保險起見把headnode設成0
3. operator=(const Matrix& a)
	- 主要功用在於把a的內容完整複製給目前這個物件
4. findTerm(int r, int c) const
	- 主要用來確認節點是否存在,有就回傳節點,沒有就回傳0
5. addTerm(int r, int c, int v)
	- v=0代表數值為0,直接回傳空值
	- 建立一個指標叫found,found不為0,v值就累加v
	- 假如相加完剛好=0,就把那個節點刪除,然後直接回傳空值
	- 假如found=0,表示原本不存在該座標,所建一個新座標,再接上原本的第一個元素，避免斷鏈
6. istream& operator>>(istream& is, Matrix& m)
	- 功能是方便輸入矩陣
7. ostream& operator<<(ostream& os, const Matrix& m)
	- 功能是方便輸出矩陣
8. Transpose() const (轉置矩陣)
	- 建立ans和定立meta初值 (因為轉置矩陣行與列互換,所以第一格填入col,第二格填入row,最後值填0)
	- 建立開頭headnode,headnode->right接回開頭
	- 建立cur代表headnode下一項
	- 如果cur還沒回到開頭,就填入座標的值,最後回傳ans
9. Add(const Matrix& b) const (陣列加法)
	- 建立ans和定立meta初值
	- 建立開頭headnode,headnode->right接回開頭
	- 如果兩個陣列行或列不相等輸出 "維度不同，無法相加" 並回傳ans
	- 建立cur代表headnode下一項
	- 如果cur還沒回到開頭,就填入座標的值,最後回傳ans (先傳a後傳b)
10. Sub(const Matrix& b) const (陣列減法)
	- 基本與加法一致 (差異在傳b的值要加個負號,表示加上負數)
11. Multiply(const Matrix& b) const (陣列乘法)
	- 建立ans和定立meta初值 (因為乘法算術原因,列乘以行,所以第一格填a的row,第二格填b的col,最後值填0)
	- 建立開頭headnode,headnode->right接回開頭
	- 如果a的col不等於b的row輸出 "維度不同，無法相加" 並回傳ans
	- 建立pA為headnode的下一項,pB為b的headnode下一項
	- 用雙迴圈來處理計算部分,如果a的col等於b的row,用addTerm最後一格直接相乘
	- 回傳ans

## 程式實作

以下為程式碼：

```cpp
#include <iostream>
using namespace std;

struct Triple
{
	int row, col, value;
};

class Matrix;

class MatrixNode
{
	friend class Matrix;
	friend istream& operator>>(istream&, Matrix&);
	friend ostream& operator<<(ostream&, const Matrix&);

private:
	MatrixNode* down, * right;
	bool head;
	union
	{
		MatrixNode* next;
		Triple triple;
	};
	MatrixNode(bool b, Triple* t)
	{
		head = b;
		if (b)
		{
			right = down = this;
			next = nullptr;
		}
		else
		{
			triple = *t;
			right = down = nullptr;
		}
	}
};

class Matrix
{
	friend istream& operator>>(istream&, Matrix&);
	friend ostream& operator<<(ostream&, const Matrix&);

public:
	Matrix();
	Matrix(const Matrix& a);
	Matrix& operator=(const Matrix& a);
	~Matrix();

	Matrix Add(const Matrix& b) const;
	Matrix Sub(const Matrix& b) const;
	Matrix Multiply(const Matrix& b) const;
	Matrix Transpose() const;

private:
	MatrixNode* headnode;

	void clear();
	void addTerm(int r, int c, int v);
	MatrixNode* findTerm(int r, int c) const;
};

Matrix::Matrix()
{
	Triple meta = { 0, 0, 0 };
	headnode = new MatrixNode(false, &meta);
	headnode->right = headnode;
	headnode->down = headnode;
}

void Matrix::clear()
{
	if (!headnode) return;
	MatrixNode* cur = headnode->right;
	while (cur != headnode)
	{
		MatrixNode* temp = cur;
		cur = cur->right;
		delete temp;
	}
	delete headnode;
	headnode = nullptr;
}

Matrix::~Matrix()
{
	clear();
}

Matrix::Matrix(const Matrix& a)
{
	Triple meta = { 0, 0, 0 };
	headnode = new MatrixNode(false, &meta);
	headnode->right = headnode;
	*this = a;
}

Matrix& Matrix::operator=(const Matrix& a)
{
	if (this == &a) return *this;

	clear();
	Triple meta = a.headnode->triple;
	meta.value = 0;
	headnode = new MatrixNode(false, &meta);
	headnode->right = headnode;

	MatrixNode* cur = a.headnode->right;
	while (cur != a.headnode)
	{
		addTerm(cur->triple.row, cur->triple.col, cur->triple.value);
		cur = cur->right;
	}
	return *this;
}

MatrixNode* Matrix::findTerm(int r, int c) const
{
	MatrixNode* cur = headnode->right;
	while (cur != headnode)
	{
		if (cur->triple.row == r && cur->triple.col == c)
			return cur;
		cur = cur->right;
	}
	return nullptr;
}

void Matrix::addTerm(int r, int c, int v)
{
	if (v == 0) return;

	MatrixNode* found = findTerm(r, c);
	if (found != nullptr)
	{
		found->triple.value += v;
		if (found->triple.value == 0)
		{
			MatrixNode* prev = headnode;
			MatrixNode* cur = headnode->right;
			while (cur != found)
			{
				prev = cur;
				cur = cur->right;
			}
			prev->right = found->right;
			delete found;
			headnode->triple.value--;
		}
		return;
	}

	Triple t = { r, c, v };
	MatrixNode* node = new MatrixNode(false, &t);
	node->right = headnode->right;
	headnode->right = node;
	headnode->triple.value++;
}

istream& operator>>(istream& is, Matrix& m)
{
	int rows, cols, terms;
	is >> rows >> cols >> terms;

	m.clear();
	Triple meta = { rows, cols, 0 };
	m.headnode = new MatrixNode(false, &meta);
	m.headnode->right = m.headnode;

	for (int i = 0; i < terms; ++i)
	{
		int r, c, v;
		is >> r >> c >> v;
		m.addTerm(r, c, v);
	}
	return is;
}

ostream& operator<<(ostream& os, const Matrix& m)
{
	os << m.headnode->triple.row << " "
	   << m.headnode->triple.col << " "
	   << m.headnode->triple.value << "\n";

	MatrixNode* cur = m.headnode->right;
	while (cur != m.headnode)
	{
		os << cur->triple.row << " "
		   << cur->triple.col << " "
		   << cur->triple.value << "\n";
		cur = cur->right;
	}
	return os;
}

Matrix Matrix::Transpose() const
{
	Matrix ans;
	Triple meta = { headnode->triple.col, headnode->triple.row, 0 };
	ans.headnode = new MatrixNode(false, &meta);
	ans.headnode->right = ans.headnode;

	MatrixNode* cur = headnode->right;
	while (cur != headnode)
	{
		ans.addTerm(cur->triple.col, cur->triple.row, cur->triple.value);
		cur = cur->right;
	}
	return ans;
}

Matrix Matrix::Add(const Matrix& b) const
{
	Matrix ans;
	Triple meta = { headnode->triple.row, headnode->triple.col, 0 };
	ans.headnode = new MatrixNode(false, &meta);
	ans.headnode->right = ans.headnode;

	if (headnode->triple.row != b.headnode->triple.row ||
		headnode->triple.col != b.headnode->triple.col)
	{
		cout << "維度不同，無法相加" << endl;
		return ans;
	}

	MatrixNode* cur = headnode->right;
	while (cur != headnode)
	{
		ans.addTerm(cur->triple.row, cur->triple.col, cur->triple.value);
		cur = cur->right;
	}

	cur = b.headnode->right;
	while (cur != b.headnode)
	{
		ans.addTerm(cur->triple.row, cur->triple.col, cur->triple.value);
		cur = cur->right;
	}
	return ans;
}

Matrix Matrix::Sub(const Matrix& b) const
{
	Matrix ans;
	Triple meta = { headnode->triple.row, headnode->triple.col, 0 };
	ans.headnode = new MatrixNode(false, &meta);
	ans.headnode->right = ans.headnode;

	if (headnode->triple.row != b.headnode->triple.row ||
		headnode->triple.col != b.headnode->triple.col)
	{
		cout << "維度不同，無法相減" << endl;
		return ans;
	}

	MatrixNode* cur = headnode->right;
	while (cur != headnode)
	{
		ans.addTerm(cur->triple.row, cur->triple.col, cur->triple.value);
		cur = cur->right;
	}

	cur = b.headnode->right;
	while (cur != b.headnode)
	{
		ans.addTerm(cur->triple.row, cur->triple.col, -cur->triple.value);
		cur = cur->right;
	}
	return ans;
}

Matrix Matrix::Multiply(const Matrix& b) const
{
	Matrix ans;
	Triple meta = { headnode->triple.row, b.headnode->triple.col, 0 };
	ans.headnode = new MatrixNode(false, &meta);
	ans.headnode->right = ans.headnode;

	if (headnode->triple.col != b.headnode->triple.row)
	{
		cout << "維度不符，無法相乘" << endl;
		return ans;
	}

	MatrixNode* pA = headnode->right;
	while (pA != headnode)
	{
		MatrixNode* pB = b.headnode->right;
		while (pB != b.headnode)
		{
			if (pA->triple.col == pB->triple.row)
			{
				ans.addTerm(pA->triple.row, pB->triple.col,
							pA->triple.value * pB->triple.value);
			}
			pB = pB->right;
		}
		pA = pA->right;
	}
	return ans;
}

int main()
{
	int op, s = 1;
	Matrix a, b;

	cout << "請輸入矩陣a" << endl;
	cin >> a;
	cout << "請輸入矩陣b" << endl;
	cin >> b;

	while (s == 1)
	{
		cout << "請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣, 6:結束):";
		cin >> op;
		switch (op)
		{
		case 1:
			cout << a.Add(b);
			break;
		case 2:
			cout << a.Sub(b);
			break;
		case 3:
			cout << a.Multiply(b);
			break;
		case 4:
		{
			char n;
			cout << "請選擇要轉置的矩陣(a/b): ";
			cin >> n;
			if (n == 'a' || n == 'A') cout << a.Transpose();
			else if (n == 'b' || n == 'B') cout << b.Transpose();
			else cout << "輸入錯誤" << endl;
			break;
		}
		case 5:
			cout << "矩陣a:\n" << a;
			cout << "矩陣b:\n" << b;
			break;
		case 6:
			s = 0;
			break;
		default:
			cout << "輸入錯誤" << endl;
			break;
		}
	}
	return 0;
}
```

## 效能分析

### 1. findTerm(r, c)  時間複雜度： $O(t)$  空間複雜度： $O(1)$
- 平均時間複雜度為 $O(t)$ ，因為串列沒有排序也沒有索引，每次查詢都必須從 headnode->right 沿著 right 指標線性比對座標直到找到或繞回起點；空間複雜度為 $O(1)$ ，只需一個 cur 走訪指標，不配置額外記憶體
### 2. addTerm(r, c, v)  時間複雜度： $O(t)$  空間複雜度： $O(1)$
- 平均時間複雜度為 $O(t)$ ，內部先呼叫 findTerm 找同座標節點，若累加後變成 0 還要再掃描一次找出前驅節點並刪除；空間複雜度為 $O(1)$ ，只使用少量區域變數，新增或刪除節點屬於串列本身的結構變動而非額外輔助空間
### 3. operator>>  時間複雜度： $O(t^2)$  空間複雜度： $O(t)$
- 平均時間複雜度為 $O(t^2)$ ，讀入 $t$ 筆三元組時每筆都會呼叫 addTerm，串列越長比對次數越多，累計約呈平方成長；空間複雜度為 $O(t)$ ，會建立 headnode 與實際非零項對應的節點集合來保存整張矩陣
### 4. operator<<  時間複雜度： $O(t)$  空間複雜度： $O(1)$
- 平均時間複雜度為 $O(t)$ ，只需從 headnode->right 依序走到 headnode 印出所有非零三元組即可；空間複雜度為 $O(1)$ ，僅靠走訪指標輸出內容，不另外配置節點
### 5. clear() / ~Matrix()  時間複雜度： $O(t)$  空間複雜度： $O(1)$
- 平均時間複雜度為 $O(t)$ ，必須逐一走訪每個非零節點執行 delete，最後再回收 headnode；空間複雜度為 $O(1)$ ，回收過程只需要 cur 與 temp 兩個暫存指標
### 6. operator=  時間複雜度： $O(t_A^2)$  空間複雜度： $O(t_A)$
- 平均時間複雜度為 $O(t_A^2)$ ，先清空舊資料後，會逐一走訪來源矩陣 A 的節點並呼叫 addTerm 重新插入；空間複雜度為 $O(t_A)$ ，目標矩陣需要配置與 A 非零項數量相當的節點空間
### 7. Transpose()  時間複雜度： $O(t_A^2)$  空間複雜度： $O(t_A)$
- 平均時間複雜度為 $O(t_A^2)$ ，走訪 A 的每個非零項並互換行列後呼叫 addTerm 放進結果矩陣，每次插入仍會觸發線性掃描；空間複雜度為 $O(t_A)$ ，轉置後非零項數量不變，結果矩陣需配置對應數量的節點
### 8. Add(b) / Sub(b)  時間複雜度： $O((t_A + t_B)^2)$  空間複雜度： $O(t_{\text{ans}})$
- 平均時間複雜度為 $O((t_A + t_B)^2)$ ，先把 A 的非零項塞進結果矩陣，再把 B（減法會取負號）逐一呼叫 addTerm 合併，同座標會累加或互消；空間複雜度為 $O(t_{\text{ans}})$ ，結果矩陣依最終保留的非零項數配置節點
### 9. Multiply(b)  時間複雜度： $O(t_A \cdot t_B \cdot \bar{t})$  空間複雜度： $O(t_{\text{ans}})$
- 平均時間複雜度為 $O(t_A \cdot t_B \cdot \bar{t})$ ，雙層走訪 A 與 B 的非零節點配對檢查 a.col == b.row，每次命中再呼叫 addTerm 累加到結果串列，因此受配對命中率與結果長度共同影響；空間複雜度為 $O(t_{\text{ans}})$ ，結果矩陣依乘積後非零項數量配置節點空間

## 測試與驗證

### 測試案例

| 測試項目                   | 輸入資料 (a 與 b)                                           | 操作選項 | 預期輸出結果                                  | 驗證重點                                       |
|---------------------------|------------------------------------------------------------|----------|----------------------------------------------|-----------------------------------------------|
| 1.  正常輸入與輸出         | a: 3 3 2 -> (0,0,1), (1,2,3)	b: 3 3 2 -> (0,0,4), (2,1,5) | 5        | 印出 矩陣a 與 矩陣b 的維度、非零項數與三元組清單 | operator>>、operator<<、環狀串列走訪          |
| 2.  矩陣加法 (含同座標合併) | a: 2 2 2 -> (0,0,2), (0,1,3)	b: 2 2 2 -> (0,0,4), (1,1,1) | 1        | 2 2 3，含 (0,0,6), (0,1,3), (1,1,1)           | Add() 與 addTerm() 累加邏輯                 |
| 3.  矩陣加法 (互消為零)     | a: 2 2 1 -> (0,1,5)	b: 2 2 1 -> (0,1,-5)                 | 1        | 2 2 0（無三元組輸出）                          | 消去成 0 時節點刪除與 nnz--                    |
| 4.  矩陣減法 (含負號與互消) | a: 2 2 2 -> (0,0,5), (1,0,2)	b: 2 2 2 -> (0,0,5), (0,1,3) | 2        | 2 2 2，含 (1,0,2), (0,1,-3)                   | Sub() 變號、互消刪除與 nnz 正確性              |
| 5.  矩陣乘法 (非方陣)      | a: 2 3 2 -> (0,0,1), (0,2,2)	b: 3 2 2 -> (0,1,3), (2,1,4) | 3        | 2 2 1，含 (0,1,11)                            | a.col == b.row 條件、結果維度為 2x2           |
| 6.  矩陣乘法 (內積為零)    | a: 2 2 1 -> (0,0,2)	b: 2 2 1 -> (1,1,3)                  | 3        | 2 2 0（無三元組輸出）                          | 乘積為 0 時不建立多餘節點                      |
| 7.  矩陣轉置 (長方形)      | a: 2 3 2 -> (0,2,7), (1,0,4)	b: 2 2 0                     | 4 -> a   | 3 2 2，含 (2,0,7), (0,1,4)                    | Transpose() 行列互換與 nnz 不變               |
| 8.  維度不符防呆 (加減法)  | a: 2 3 0	b: 2 2 0                                         | 1/2      | 印出維度不符訊息，回傳空矩陣 2 3 0              | 錯誤檢查與 clear()/ ~Matrix() 安全回收 |
| 9.  維度不符防呆 (乘法)    | a: 2 2 0	b: 3 2 0                                         | 3        | 印出維度不符訊息，回傳空矩陣 2 2 0              | Multiply() 維度檢查                          |
| 10. 零值輸入與重複座標     | a: 2 2 3 -> (0,0,0), (1,1,2), (1,1,3)	b: 2 2 0             | 5        | a 輸出 2 2 1，僅 (1,1,5)                      | v == 0 略過與同座標累加                       |
| 11. 自我賦值與連續輸出     | 同 正常輸入與輸出 (搭配程式內a = a;測試)                      | 5 -> 6   | 資料不流失、正常結束且無記憶體錯誤               | operator= 防自我賦值與解構子清理              |
| 12. 無效選單與結束流程     | 同 正常輸入與輸出                                            | 9 -> 6   | 印出 輸入錯誤 後回到選單，輸入 6 正常退出        | default 分支與 while (s == 1) 終止        |

### 編譯與執行指令

```shell
g++ -std=c++17 -Wall -Wextra 資料結構h4.cpp -o 資料結構h4.exe
.\資料結構h4.exe
請輸入矩陣a
3 3 2
0 0 1
1 2 3
請輸入矩陣b
3 3 2
0 0 4
2 1 5
請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣, 6:結束):1
3 3 3
2 1 5
0 0 5
1 2 3
請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣, 6:結束):2
3 3 3
2 1 -5
0 0 -3
1 2 3
請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣, 6:結束):3
3 3 2
0 0 4
1 1 15
請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣, 6:結束):4
請選擇要轉置的矩陣(a/b): a
3 3 2
0 0 1
2 1 3
請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣, 6:結束):5
矩陣a:
3 3 2
1 2 3
0 0 1
矩陣b:
3 3 2
2 1 5
0 0 4
請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣, 6:結束):6

```

## 申論及開發報告

這次作業主要在完善程式功能與完善類別，很多的程式片段都可以從之前的作業或深碗練習中找到，課本應該也有一些，但是難就難在要把它組合成一個完整的程式，這非常的耗時間，也非常消耗精力，我認為整體來說對我是相當有難度的挑戰

