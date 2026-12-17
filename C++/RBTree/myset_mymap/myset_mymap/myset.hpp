#pragma once
#include"RBTree.h"

namespace lv {
	template<class K>
	class set
	{
	public:


		struct KeyOfT
		{
			const K& operator()(const K& data)
			{
				return data;
			}
		};

		typedef RBTree<K, const K, KeyOfT> RBTree;

		bool insert(const K& data)
		{
			return _rb.Insert(data);
		}


	private:
		RBTree _rb;
	};
}