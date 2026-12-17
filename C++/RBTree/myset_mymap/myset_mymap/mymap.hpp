#pragma once
#include"RBTree.h"

// 实现步骤：
// 1、实现红⿊树
// 2、封装map和set框架，解决KeyOfT
// 3、iterator
// 4、const_iterator
// 5、key不⽀持修改的问题
// 6、operator[]

namespace lv {
	template<class K,class V>
	class map 
	{
	public:
		
		struct KeyOfT
		{
			const K& operator()(const pair<const K, V>& data)
			{
				return data.first;
			}
		};

		typedef RBTree<K,pair<const K, V>, KeyOfT> RBTree;
		typedef typename RBTree::iterator iterator;//typename告诉编译器这是一个类型，而不是全局变量
		// 要实现const_iterator 不仅仅在上层map将模板T传入const<pair<>>因为上层的T会影响到下层构造iterator时_it的类型产生Node<T>,Node<const T>两种不匹配的类型
		// 对于红黑树内部节点，节点数据类型为Node<int>可修改的，我们实现const_iterator仅仅只为了在*，->返回的数据类型为const T
		// 所以第一种实现也就是构造两份iterator，一份*,->返回T&，T*，另一份返回const版本
		// 冗余的代码实现，其他功能都一致，所以我们可以服用模板功能，为返回值设置两套类型模板，只需在上层map构造iterator时，显示的传入即可
		// <T(用来构造Node节点),T&(决定了*返回值),T*(决定了->的返回值)>
		typedef typename RBTree::const_iterator const_iterator;



		bool insert(const pair<K, V>& kv)
		{
			return _rb.Insert(kv);
		}

		iterator begin()
		{
			return _rb.begin();
		}

		iterator end()
		{
			return _rb.end();
		}

		const_iterator begin() const
		{
			return _rb.begin();
		}

		const_iterator end() const
		{
			return _rb.end();
		}

	private:
		RBTree _rb;
	};
}

