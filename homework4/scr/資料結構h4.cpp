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
	MatrixNode* headnode; // 標頭節點：triple 存 (rows, cols, nnz)，right 串所有非零節點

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
			// 變成 0 就從串列刪掉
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

	// 先把 a 的非零項放進 ans
	MatrixNode* cur = headnode->right;
	while (cur != headnode)
	{
		ans.addTerm(cur->triple.row, cur->triple.col, cur->triple.value);
		cur = cur->right;
	}

	// 再把 b 的非零項加進 ans（同位置會自動相加）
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

	// b 的項取負號再加進去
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

	// 兩層走訪：a 的 (i, k) 乘上 b 的 (k, j)，累加到 ans 的 (i, j)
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
