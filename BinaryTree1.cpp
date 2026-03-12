#include<bits/stdc++.h>
using namespace std;

struct Node {
	int val;
	Node* left;
	Node* right;

	int sum;   // sum from root to this node // done by sir done by me
	int height; // done by me
	int level; // done by sir done by me
	int Max; // done by me
	int subMax; // done by me
	int subSum; // done by me 
	int rank;
	int sunrank;
	Node(int v) {
		val = v;
		left = right = NULL;
	}
};

void Level(Node* root,int l)
{	if(root) {
		root->level=l;
		Level(root->left,l+1);
		Level(root->right,l+1);

	}
}
void PathSum(Node* root, int currentSum) {
	if (root == NULL) return;

	root->sum = currentSum + root->val;

	PathSum(root->left, root->sum);
	PathSum(root->right, root->sum);
}

void level(Node *root,int l)
{
	if(root)
	{
		root->level=l;
		level(root->left,l+1);
		level(root->right,l+1);
	}
	else
	{
		return;
	}
}
void pathsum_r(Node *root,int currentSum)
{
	if(root)
	{
		root->sum=currentSum+root->val;
		pathsum_r(root->left,root->sum);
		pathsum_r(root->right,root->sum);
	}

}
void print(Node* root) {
	if (!root) return;

	cout << "Node " << root->val << " -> Path Sum = " << root->sum << endl;

	print(root->left);
	print(root->right);
}

void PathMax(Node *root,int currentMax)
{
	if(!root) return;
	root->Max=max(currentMax,root->val);
	PathMax(root->left,root->Max);
	PathMax(root->right,root->Max);
}

int height(Node *root)
{
	int a,b;
	if(root)
	{	
		a=height(root->left);
		b=height(root->right);
	}
	else
	{
		return -1;
	}
	root->height=max(a+1,b+1);
	return root->height;
}


int subMax(Node *root)
{
	int a,b;
	if(root)
	{
		a=subMax(root->left);
		b=subMax(root->right);
	}
	else
	{
		return INT_MIN;
	}
	int max1=max(a,b);
	root->subMax=max(root->val,max1);
	return root->subMax;
}
int subSum(Node *root)
{
	int a,b;
	if(root)
	{
		a=subSum(root->left);
		b=subSum(root->right);
	}
	else
	{
		return 0;
	}
	root->subSum=a+b+root->val;
	return root->subSum;
}
Node* CreateTree(int l, int r) {
	if(l>r) return NULL;
	int m;
	m=(l+r)/2;

	Node* root = new Node(rand()%10000);
	root->left=CreateTree(l,m-1);
	root->right=CreateTree(m+1,r);
	return root;
}
void iterative_sum_max(Node *root)
{
	struct state{Node *n;int sum;int max;};
	stack<state> sp;
	sp.push({root,root->val,root->val});
	while(!sp.empty())
	{
		if(!root) return;
		state curr;
		curr=sp.top();
		sp.pop();
		root=curr.n;     
		root->sum=curr.sum;
		root->Max=curr.max;
		if(root->right) sp.push({root->right,curr.sum+root->right->val,max(curr.max,root->right->val)});
		if(root->left) sp.push({root->left,curr.sum+root->left->val,max(curr.max,root->left->val)});

	}

}
void iterative_sub_sum_max(Node *root)
{
	stack<Node *> sp1,sp2;
	Node *node=root;
	sp1.push(node);
	while(!sp1.empty())
	{
		sp2.push(sp1.top());
		sp1.pop();
		if(sp2.top()->left) sp1.push(sp2.top()->left);
		if(sp2.top()->right) sp1.push(sp2.top()->right);
	}
	while(!sp2.empty())
	{
		Node *node=sp2.top();
		int leftsum=node->left ? node->left->subSum : 0;
		int rightsum=node->right ? node->right->subSum : 0;
		int leftmax=node->left ? node->left->subMax : INT_MIN;
		int rightmax=node->right ? node->right->subMax : INT_MIN;

		node->subSum=leftsum+rightsum+node->val;
		node->subMax = max(max(leftmax, rightmax), node->val);
	}
}

int main() {
	int n;
	cin>>n;
	Node* root = CreateTree(1,n);
	PathSum(root, 0);
	print(root);
	return 0;
}