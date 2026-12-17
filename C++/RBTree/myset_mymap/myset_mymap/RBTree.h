#pragma once
#include<iostream>
using namespace std;

enum COLOR
{
	red = 0,
	black
};

template<class T>
class RBTreeNode {
public:
	RBTreeNode<T>* _parent;
    RBTreeNode<T>* _left;
    RBTreeNode<T>* _right;
	T _data;
	COLOR _color;

	RBTreeNode(const T& kv)
		:_data(kv),
		_parent(nullptr),
		_left(nullptr),
		_right(nullptr),
		_color(red)
	{

	}
};

// iterator的封装
template<class T,class Ref,class Ptr>
struct iterator
{
    typedef RBTreeNode<T> Node;
    typedef iterator<T, Ref, Ptr> Self;

    Node* _it;

    iterator(Node* node = nullptr)
        :_it(node)
    {};

    Ref operator* () const
    {
        return _it->_data;
    }

    Ptr operator-> () const
    {
        return &(_it->_data);
    }

    Self& operator++()
    {
        Node* cur = _it;
        
        if (cur->_right)
        {
            cur = cur->_right;

            while (cur->_left)
            {
                cur = cur->_left;
            }
        }
        else
        {
            Node* parent = cur->_parent;

            while (parent && cur == parent->_right)
            {
                cur = parent;
                parent = cur->_parent;
            }

            cur = parent;
        }
        _it = cur;
        return *this;
    }

    bool operator== (const Self& other)
    {
        return _it == other._it;
    }

    bool operator!= (const Self& other)
    {
        return !(_it == other._it);
    }
};


// 实现红黑树的插入查找

template<class K,class T,class KeyOfT>
class RBTree {

public:

	typedef RBTreeNode<T> Node;
    typedef ::iterator<T,T&,T*> iterator;//解决命名冲突的问题
    typedef ::iterator<T,const T&,const T*> const_iterator;

    RBTree()
        :_root(nullptr)
    {};

    //平衡检测，依照四条规则检测，首先根的是黑色的，然后各条支路的黑色节点数目要一致
    //bool IsBalance()
    //{
    //    if (_root == nullptr) return true;
    //    if (_root->_color == red) return false;

    //    int ref = 0;    // 最左路径的黑节点数，作为基准
    //    for (Node* cur = _root; cur; cur = cur->_left)
    //        if (cur->_color == black) ++ref;

    //    return Check(_root, 0, ref);
    //}

    //
    iterator begin()
    {
        Node* cur = _root;
        while (cur && cur->_left)
        {
            cur = cur->_left;
        }

        return iterator(cur);
    }

    iterator end()
    {
        return iterator(nullptr);
    }

    const_iterator begin() const
    {
        Node* cur = _root;
        while (cur && cur->_left)
        {
            cur = cur->_left;
        }

        return const_iterator(cur);
    }

    const_iterator end() const
    {
        return const_iterator(nullptr);
    }


    bool Insert(const T& data)
    {
        if (_root == nullptr)
        {
            _root = new Node(data);
            _root->_color = black;
            return true;
        }

        Node* cur = _root;
        Node* parent = nullptr;

        KeyOfT kot;
        
        while (cur)
        {
            //新节点小于cur，往左走
            if (kot(cur->_data) > kot(data))
            {
                parent = cur;
                cur = cur->_left;
            }
            else if (kot(cur->_data) < kot(data))
            {
                parent = cur;
                cur = cur->_right;
            }
            else
            {
                return false;
            }
        }
        //要在查找之后开辟，防止内存泄露
        Node* newnode = new Node(data);
        newnode->_color = red;


        if (kot(newnode->_data) < kot(parent->_data))
        {
            parent->_left = newnode;
        }
        else
        {
            parent->_right = newnode;
        }
        cur = newnode;
        newnode->_parent = parent;
        
        

        

        //插入红色节点，开始判断父亲的颜色

        while (parent && parent->_color == red)
        {
            Node* grandfather = parent->_parent;

            if (parent == grandfather->_left)
            {
                Node* uncle = grandfather->_right;
                //叔叔存在且为红
                if (uncle && uncle->_color == red)
                {
                    // p和c变黑，g变红，向上传递
                    grandfather->_color = red;
                    parent->_color = uncle->_color = black;

                    cur = grandfather;
                    parent = cur->_parent;
                }
                else
                {
                    //叔叔存在且为黑，c是从下面传上来的，要让p变黑色
                    //一边大的话单旋+变色
                    if (cur == parent->_left)
                    {
                        RotateR(grandfather);
                        grandfather->_color = red;
                        parent->_color = black;
                    }
                    else
                    {
                        RotateLR(grandfather);
                        cur->_color = black;
                        grandfather->_color = red;
                    }
                    break;
                }
            }
            else
            {
                Node* uncle = grandfather->_left;
                if (uncle && uncle->_color == red)
                {
                    // p和u变黑，g变红
                    grandfather->_color = red;
                    parent->_color = uncle->_color = black;

                    cur = grandfather;
                    parent = cur->_parent;
                }
                else
                {
                    //叔叔存在且为黑，c是从下面传上来的，要让p变黑色
                    //一边大的话单旋+变色
                    if (cur == parent->_right)
                    {
                        RotateL(grandfather);
                        grandfather->_color = red;
                        parent->_color = black;
                    }
                    else
                    {
                        RotateRL(grandfather);
                        cur->_color = black;
                        grandfather->_color= red;
                    }
                    break;
                }
            }
        }



        _root->_color = black;
        return true;
    }


    bool Find(const K& key)
    {
        Node* cur = _root;
        KeyOfT kot;


        while (cur)
        {
            //新节点小于cur，往左走
            if (kot(cur->_data) > key)
            {
                cur = cur->_left;
            }
            else if (kot(cur->_data) < key)
            {
                cur = cur->_right;
            }
            else
            {
                return true;
            }
        }

        return false;
        
    }



private:

    //对于每一个节点需要检查自己和父亲是不是同时为红色，然后在递归左子树右子树，检查左右子树黑色节点数目是不是一样的
    //以第一条路径为基准检查
    //bool Check(Node* root, int count, int ref)
    //{
    //    if (root == nullptr) return count == ref;

    //    // 检查孩子费劲，孩子有两个，可能不存在，所以在遍历的时候，去检查父亲的和当前节点
    //    if (root->_color == red && root->_parent && root->_parent->_color == red)
    //        return false;                       // 连续红节点
    //    if (root->_color == black) ++count;

    //    return Check(root->_left, count, ref)
    //        && Check(root->_right, count, ref);
    //}

    void RotateR(Node* parent)
    {
        Node* SubL = parent->_left;
        Node* SubLR = SubL->_right;

        parent->_left = SubLR;
        if (SubLR)
            SubLR->_parent = parent;
        SubL->_right = parent;
        if (parent->_parent == nullptr)
        {
            _root = SubL;
            SubL->_parent = nullptr;
        }
        else
        {
            if (parent == parent->_parent->_left)
            {
                parent->_parent->_left = SubL;
            }
            else
            {
                parent->_parent->_right = SubL;
            }

        }
        SubL->_parent = parent->_parent;
        parent->_parent = SubL;

    }

    //左单旋
    void RotateL(Node* parent)
    {
        Node* SubR = parent->_right;
        Node* SubRL = SubR->_left;

        parent->_right = SubRL;
        if (SubRL)
            SubRL->_parent = parent;
        SubR->_left = parent;
        if (parent->_parent == nullptr)
        {
            _root = SubR;
            SubR->_parent = nullptr;
        }
        else
        {
            if (parent == parent->_parent->_left)
            {
                parent->_parent->_left = SubR;
            }
            else
            {
                parent->_parent->_right = SubR;
            }

        }
        SubR->_parent = parent->_parent;
        parent->_parent = SubR;
    }

    //双旋
    //左右旋
    void RotateLR(Node* parent)
    {
        Node* SubL = parent->_left;
        Node* SubLR = SubL->_right;

        
        RotateL(SubL);
        RotateR(parent);


    }

    //左双旋
    //右左双旋
    void RotateRL(Node* parent)
    {
        Node* SubR = parent->_right;
        Node* SubRL = SubR->_left;

        RotateR(SubR);
        RotateL(parent);

        
        }
	Node* _root;
};