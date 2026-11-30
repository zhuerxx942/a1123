#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode
{
    char data;
    struct BiTNode* lchild, * rchild;
} BiTNode, * BiTree;

// 新建结点
BiTree NewNode(char ch)
{
    BiTree p = (BiTree)malloc(sizeof(BiTNode));
    p->data = ch;
    p->lchild = NULL;
    p->rchild = NULL;
    return p;
}

//层次遍历
void LevelOrder(BiTree T)
{
    if (T == NULL)
    {
        printf("空树\n");
        return;
    }
    BiTree queue[100];
    int front = 0, rear = 0;
    queue[rear++] = T;
    while (front < rear)
    {
        BiTree p = queue[front++];
        printf("%c ", p->data);
        if (p->lchild != NULL)
            queue[rear++] = p->lchild;
        if (p->rchild != NULL)
            queue[rear++] = p->rchild;
    }
    printf("\n");
}

//统计总结点个数
int CountNode(BiTree T)
{
    if (T == NULL)
        return 0;
    return CountNode(T->lchild) + CountNode(T->rchild) + 1;
}

//统计叶子结点
int CountLeaf(BiTree T)
{
    if (T == NULL)
        return 0;
    if (T->lchild == NULL && T->rchild == NULL)
        return 1;
    return CountLeaf(T->lchild) + CountLeaf(T->rchild);
}

//求树的高度
int TreeDepth(BiTree T)
{
    int l, r;
    if (T == NULL)
        return 0;
    l = TreeDepth(T->lchild);
    r = TreeDepth(T->rchild);
    return (l > r ? l : r) + 1;
}

int main()
{
    //手动构造这棵树：A是根，左B，右E；B左C，右D；E左F
    BiTree A = NewNode('A');
    BiTree B = NewNode('B');
    BiTree C = NewNode('C');
    BiTree D = NewNode('D');
    BiTree E = NewNode('E');
    BiTree F = NewNode('F');

    A->lchild = B;
    A->rchild = E;
    B->lchild = C;
    B->rchild = D;
    E->lchild = F;

    printf("层次遍历结果：");
    LevelOrder(A);
    printf("结点总数：%d\n", CountNode(A));
    printf("叶子结点数：%d\n", CountLeaf(A));
    printf("二叉树深度：%d\n", TreeDepth(A));

    return 0;
}

