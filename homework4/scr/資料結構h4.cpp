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
	MatrixNode(bool, Triple*);
};

MatrixNode::MatrixNode(bool b, Triple* t)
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
	static Matrix Transpose(const Matrix& m);
	Matrix Transpose() const;

private:
	MatrixNode* headnode;

	void clear();
	void insert(int r, int c, int v);
	MatrixNode* findHead(int idx, bool isRow) const;
};

Matrix::Matrix()
{
	Triple meta = { 0, 0, 0 };
	headnode = new MatrixNode(false, &meta);
	headnode->right = headnode->down = headnode;
}

void Matrix::clear()
{
	if (!headnode) return;

	if (headnode->right != headnode)
	{
		int numRows = headnode->triple.row;
		int numCols = headnode->triple.col;
		int p = (numRows > numCols) ? numRows : numCols;

		MatrixNode* curHead = headnode->right;
		for (int i = 0; i < p; ++i)
		{
			MatrixNode* nextHead = curHead->next;
			MatrixNode* cur = curHead->right;
			while (cur != curHead)
			{
				MatrixNode* del = cur;
				cur = cur->right;
				delete del;
			}
			delete curHead;
			curHead = nextHead;
		}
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
	headnode->right = headnode->down = headnode;
	*this = a;
}

Matrix& Matrix::operator=(const Matrix& a)
{
	if (this == &a) return *this;

	clear();
	int numRows = a.headnode->triple.row;
	int numCols = a.headnode->triple.col;
	Triple meta = { numRows, numCols, 0 };
	headnode = new MatrixNode(false, &meta);

	int p = (numRows > numCols) ? numRows : numCols;
	if (p == 0)
	{
		headnode->right = headnode->down = headnode;
		return *this;
	}

	MatrixNode** headArr = new MatrixNode * [p];
	for (int i = 0; i < p; ++i)
	{
		headArr[i] = new MatrixNode(true, nullptr);
	}

	MatrixNode* last = headArr[0];
	for (int i = 1; i < p; ++i)
	{
		last->next = headArr[i];
		last = headArr[i];
	}
	last->next = headnode;
	headnode->right = headArr[0];
	headnode->down = headArr[0];

	MatrixNode* srcHead = a.headnode->right;
	for (int i = 0; i < numRows; ++i)
	{
		MatrixNode* cur = srcHead->right;
		while (cur != srcHead)
		{
			insert(cur->triple.row, cur->triple.col, cur->triple.value);
			cur = cur->right;
		}
		srcHead = srcHead->next;
	}

	delete[] headArr;
	return *this;
}

MatrixNode* Matrix::findHead(int idx, bool isRow) const
{
	MatrixNode* cur = headnode->right;
	for (int i = 0; i < idx; ++i)
	{
		cur = cur->next;
	}
	return (isRow || cur != headnode) ? cur : nullptr;
}

void Matrix::insert(int r, int c, int v)
{
	int numRows = headnode->triple.row;
	int numCols = headnode->triple.col;
	if (r < 0 || r >= numRows || c < 0 || c >= numCols) return;

	MatrixNode* rHead = findHead(r, true);
	MatrixNode* cHead = findHead(c, false);

	MatrixNode* prevR = rHead;
	MatrixNode* curR = rHead->right;
	while (curR != rHead && curR->triple.col < c)
	{
		prevR = curR;
		curR = curR->right;
	}

	if (curR != rHead && curR->triple.col == c)
	{
		if (v == 0)
		{
			prevR->right = curR->right;
			MatrixNode* prevC = cHead;
			MatrixNode* curC = cHead->down;
			while (curC != cHead && curC != curR)
			{
				prevC = curC;
				curC = curC->down;
			}
			if (curC == curR) prevC->down = curR->down;
			delete curR;
			headnode->triple.value--;
		}
		else
		{
			curR->triple.value = v;
		}
		return;
	}

	if (v == 0) return;

	Triple t = { r, c, v };
	MatrixNode* node = new MatrixNode(false, &t);
	node->right = curR;
	prevR->right = node;

	MatrixNode* prevC = cHead;
	MatrixNode* curC = cHead->down;
	while (curC != cHead && curC->triple.row < r)
	{
		prevC = curC;
		curC = curC->down;
	}
	node->down = curC;
	prevC->down = node;
	headnode->triple.value++;
}

istream& operator>>(istream& is, Matrix& m)
{
	int numRows, numCols, numTerms;
	if (!(is >> numRows >> numCols >> numTerms)) return is;

	m.clear();
	Triple meta = { numRows, numCols, 0 };
	m.headnode = new MatrixNode(false, &meta);

	int p = (numRows > numCols) ? numRows : numCols;
	if (p == 0)
	{
		m.headnode->right = m.headnode->down = m.headnode;
		return is;
	}

	MatrixNode** headArr = new MatrixNode * [p];
	for (int i = 0; i < p; ++i)
	{
		headArr[i] = new MatrixNode(true, nullptr);
	}

	MatrixNode* last = headArr[0];
	for (int i = 1; i < p; ++i)
	{
		last->next = headArr[i];
		last = headArr[i];
	}
	last->next = m.headnode;
	m.headnode->right = headArr[0];
	m.headnode->down = headArr[0];

	for (int k = 0; k < numTerms; ++k)
	{
		int r, c, v;
		is >> r >> c >> v;
		m.insert(r, c, v);
	}

	delete[] headArr;
	return is;
}

ostream& operator<<(ostream& os, const Matrix& m)
{
	int numRows = m.headnode->triple.row;
	int numCols = m.headnode->triple.col;
	int numTerms = m.headnode->triple.value;

	os << numRows << " " << numCols << " " << numTerms << "\n";
	MatrixNode* curHead = m.headnode->right;
	for (int i = 0; i < numRows; ++i)
	{
		MatrixNode* cur = curHead->right;
		while (cur != curHead)
		{
			os << cur->triple.row << " " << cur->triple.col << " " << cur->triple.value << "\n";
			cur = cur->right;
		}
		curHead = curHead->next;
	}
	return os;
}

Matrix Matrix::Transpose(const Matrix& m)
{
	return m.Transpose();
}

Matrix Matrix::Transpose() const
{
	int numRows = headnode->triple.row;
	int numCols = headnode->triple.col;

	Matrix result;
	result.clear();
	Triple meta = { numCols, numRows, 0 };
	result.headnode = new MatrixNode(false, &meta);

	int p = (numCols > numRows) ? numCols : numRows;
	if (p == 0)
	{
		result.headnode->right = result.headnode->down = result.headnode;
		return result;
	}

	MatrixNode** headArr = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) headArr[i] = new MatrixNode(true, nullptr);
	MatrixNode* last = headArr[0];
	for (int i = 1; i < p; ++i)
	{
		last->next = headArr[i];
		last = headArr[i];
	}
	last->next = result.headnode;
	result.headnode->right = headArr[0];
	result.headnode->down = headArr[0];
	delete[] headArr;

	MatrixNode* curHead = headnode->right;
	for (int i = 0; i < numRows; ++i)
	{
		MatrixNode* cur = curHead->right;
		while (cur != curHead)
		{
			result.insert(cur->triple.col, cur->triple.row, cur->triple.value);
			cur = cur->right;
		}
		curHead = curHead->next;
	}
	return result;
}

Matrix Matrix::Add(const Matrix& b) const
{
	int numRows = headnode->triple.row;
	int numCols = headnode->triple.col;

	Matrix result;
	result.clear();
	Triple meta = { numRows, numCols, 0 };
	result.headnode = new MatrixNode(false, &meta);

	int p = (numRows > numCols) ? numRows : numCols;
	if (p == 0)
	{
		result.headnode->right = result.headnode->down = result.headnode;
		return result;
	}

	MatrixNode** headArr = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) headArr[i] = new MatrixNode(true, nullptr);
	MatrixNode* last = headArr[0];
	for (int i = 1; i < p; ++i)
	{
		last->next = headArr[i];
		last = headArr[i];
	}
	last->next = result.headnode;
	result.headnode->right = headArr[0];
	result.headnode->down = headArr[0];
	delete[] headArr;

	if (numRows != b.headnode->triple.row || numCols != b.headnode->triple.col)
	{
		cerr << "矩陣維度不符，無法相加" << endl;
		return result;
	}

	MatrixNode* hA = headnode->right;
	MatrixNode* hB = b.headnode->right;
	for (int i = 0; i < numRows; ++i)
	{
		MatrixNode* pA = hA->right;
		MatrixNode* pB = hB->right;
		while (pA != hA && pB != hB)
		{
			if (pA->triple.col < pB->triple.col)
			{
				result.insert(i, pA->triple.col, pA->triple.value);
				pA = pA->right;
			}
			else if (pB->triple.col < pA->triple.col)
			{
				result.insert(i, pB->triple.col, pB->triple.value);
				pB = pB->right;
			}
			else
			{
				int sum = pA->triple.value + pB->triple.value;
				if (sum != 0) result.insert(i, pA->triple.col, sum);
				pA = pA->right;
				pB = pB->right;
			}
		}
		while (pA != hA)
		{
			result.insert(i, pA->triple.col, pA->triple.value);
			pA = pA->right;
		}
		while (pB != hB)
		{
			result.insert(i, pB->triple.col, pB->triple.value);
			pB = pB->right;
		}
		hA = hA->next;
		hB = hB->next;
	}
	return result;
}

Matrix Matrix::Sub(const Matrix& b) const
{
	int numRows = headnode->triple.row;
	int numCols = headnode->triple.col;

	Matrix result;
	result.clear();
	Triple meta = { numRows, numCols, 0 };
	result.headnode = new MatrixNode(false, &meta);

	int p = (numRows > numCols) ? numRows : numCols;
	if (p == 0)
	{
		result.headnode->right = result.headnode->down = result.headnode;
		return result;
	}

	MatrixNode** headArr = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) headArr[i] = new MatrixNode(true, nullptr);
	MatrixNode* last = headArr[0];
	for (int i = 1; i < p; ++i)
	{
		last->next = headArr[i];
		last = headArr[i];
	}
	last->next = result.headnode;
	result.headnode->right = headArr[0];
	result.headnode->down = headArr[0];
	delete[] headArr;

	if (numRows != b.headnode->triple.row || numCols != b.headnode->triple.col)
	{
		cerr << "矩陣維度不符，無法相減" << endl;
		return result;
	}

	MatrixNode* hA = headnode->right;
	MatrixNode* hB = b.headnode->right;
	for (int i = 0; i < numRows; ++i)
	{
		MatrixNode* pA = hA->right;
		MatrixNode* pB = hB->right;
		while (pA != hA && pB != hB)
		{
			if (pA->triple.col < pB->triple.col)
			{
				result.insert(i, pA->triple.col, pA->triple.value);
				pA = pA->right;
			}
			else if (pB->triple.col < pA->triple.col)
			{
				result.insert(i, pB->triple.col, -pB->triple.value);
				pB = pB->right;
			}
			else
			{
				int diff = pA->triple.value - pB->triple.value;
				if (diff != 0) result.insert(i, pA->triple.col, diff);
				pA = pA->right;
				pB = pB->right;
			}
		}
		while (pA != hA)
		{
			result.insert(i, pA->triple.col, pA->triple.value);
			pA = pA->right;
		}
		while (pB != hB)
		{
			result.insert(i, pB->triple.col, -pB->triple.value);
			pB = pB->right;
		}
		hA = hA->next;
		hB = hB->next;
	}
	return result;
}

Matrix Matrix::Multiply(const Matrix& b) const
{
	int numRows = headnode->triple.row;
	int numCols = headnode->triple.col;
	int bRows = b.headnode->triple.row;
	int bCols = b.headnode->triple.col;

	Matrix result;
	result.clear();
	Triple meta = { numRows, bCols, 0 };
	result.headnode = new MatrixNode(false, &meta);

	int p = (numRows > bCols) ? numRows : bCols;
	if (p == 0)
	{
		result.headnode->right = result.headnode->down = result.headnode;
		return result;
	}

	MatrixNode** headArr = new MatrixNode * [p];
	for (int i = 0; i < p; ++i) headArr[i] = new MatrixNode(true, nullptr);
	MatrixNode* last = headArr[0];
	for (int i = 1; i < p; ++i)
	{
		last->next = headArr[i];
		last = headArr[i];
	}
	last->next = result.headnode;
	result.headnode->right = headArr[0];
	result.headnode->down = headArr[0];
	delete[] headArr;

	if (numCols != bRows)
	{
		cerr << "矩陣維度不符，無法相乘" << endl;
		return result;
	}

	Matrix bT = b.Transpose();
	MatrixNode* hA = headnode->right;
	for (int i = 0; i < numRows; ++i)
	{
		if (hA->right != hA)
		{
			MatrixNode* hBT = bT.headnode->right;
			for (int j = 0; j < bCols; ++j)
			{
				MatrixNode* pA = hA->right;
				MatrixNode* pB = hBT->right;
				int dot = 0;
				while (pA != hA && pB != hBT)
				{
					if (pA->triple.col < pB->triple.col)
					{
						pA = pA->right;
					}
					else if (pB->triple.col < pA->triple.col)
					{
						pB = pB->right;
					}
					else
					{
						dot += pA->triple.value * pB->triple.value;
						pA = pA->right;
						pB = pB->right;
					}
				}
				if (dot != 0) result.insert(i, j, dot);
				hBT = hBT->next;
			}
		}
		hA = hA->next;
	}
	return result;
}

int main()
{
	int op, s = 1;
	Matrix a, b;

	cout << "請輸入矩陣a" << endl;
	cin >> a;
	cout << "請輸入矩陣b" << endl;
	cin >> b;
	while (s==1)
	{
		cout << "請輸入操作選項(1:矩陣加法, 2:矩陣減法, 3:矩陣乘法, 4:矩陣轉置, 5:輸出矩陣a,b矩陣):";
		cin >> op;
		switch (op)
		{
		case 1:
		{
			Matrix c = a.Add(b);
			cout << c;
			break;
		}
		case 2:
		{
			Matrix c = a.Sub(b);
			cout << c;
			break;
		}
		case 3:
		{
			Matrix c = a.Multiply(b);
			cout << c;
			break;
		}
		case 4:
		{
			char n;
			cout << "請選擇要轉置的矩陣(a/b): ";
			cin >> n;
			if (n == 'a' || n == 'A')
			{
				cout << Matrix::Transpose(a);
			}
			else if (n == 'b' || n == 'B')
			{
				cout << Matrix::Transpose(b);
			}
			else
			{
				cout << "輸入錯誤" << endl;
			}
			break;
		}
		case 5:
		{
			cout << "矩陣a:\n" << a;
			cout << "矩陣b:\n" << b;
			break;
		}
		case 6:
		{
			s = 0;
			break;
		}
		default:
		{
			cout << "輸入錯誤" << endl;
			break;
		}
		}
	}
	return 0;
}
