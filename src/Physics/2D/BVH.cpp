#include <Engine/Physics/2D/BVH.hpp>

#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Physics/2D/PhysicsBody2D.hpp>
#include <Engine/Math/Vec.hpp>

#include <algorithm>
#include <utility>

namespace eng::phy
{

BVH::~BVH()
{
	clear();
}

void BVH::clear()
{
	m_nodes_pool.clear();
	m_last_collisions.clear();
	m_root = -1;
	m_free_list = -1;
}


int BVH::insertBody(PhysicsBody2D* body)
{
	int node_id = allocateNode();
	m_nodes_pool[node_id].body = body;
	m_nodes_pool[node_id].aabb = makeFatAABB(body->getAABB(), mth::Vec2(0.0f, 0.0f));
	m_nodes_pool[node_id].height = 0;

	insertLeaf(node_id);
	return node_id;
}

void BVH::removeBody(int node_id)
{
	if (node_id < 0 || node_id >= static_cast<int>(m_nodes_pool.size()))
		return;

	removeLeaf(node_id);
	freeNode(node_id);
}

bool BVH::updateBody(int node_id, const Collider2D::AABB& tight_aabb, mth::Vec2 displacement)
{
	if (node_id < 0 || node_id >= static_cast<int>(m_nodes_pool.size()))
		return false;

	if (m_nodes_pool[node_id].aabb.contains(tight_aabb))
		return false;

	removeLeaf(node_id);
	m_nodes_pool[node_id].aabb = makeFatAABB(tight_aabb, displacement);
	insertLeaf(node_id);
	return true;
}


void BVH::updateAABBCollisions()
{
	m_last_collisions.clear();
	if (m_root != -1)
		checkSelfCollisionsRecursive(m_root);
}

const std::vector<BVH::Pair>& BVH::getLastAABBCollisions() const
{
	return m_last_collisions;
}



int BVH::allocateNode()
{
	if (m_free_list != -1)
	{
		int node_id = m_free_list;
		m_free_list = m_nodes_pool[node_id].next_free;

		m_nodes_pool[node_id].parent    = -1;
		m_nodes_pool[node_id].left      = -1;
		m_nodes_pool[node_id].right     = -1;
		m_nodes_pool[node_id].next_free = -1;
		m_nodes_pool[node_id].height    = 0;
		m_nodes_pool[node_id].body      = nullptr;
		return node_id;
	}

	m_nodes_pool.emplace_back();
	return static_cast<int>(m_nodes_pool.size() - 1);
}

void BVH::freeNode(int node_id)
{
	m_nodes_pool[node_id].body      = nullptr;
	m_nodes_pool[node_id].parent    = -1;
	m_nodes_pool[node_id].left      = -1;
	m_nodes_pool[node_id].right     = -1;
	m_nodes_pool[node_id].height    = -1;
	m_nodes_pool[node_id].next_free = m_free_list;
	m_free_list = node_id;
}


void BVH::insertLeaf(int leaf_id)
{
	if (m_root == -1)
	{
		m_root = leaf_id;
		m_nodes_pool[m_root].parent = -1;
		return;
	}

	Collider2D::AABB leaf_aabb = m_nodes_pool[leaf_id].aabb;
	int index = m_root;

	while (!m_nodes_pool[index].isLeaf())
	{
		int left  = m_nodes_pool[index].left;
		int right = m_nodes_pool[index].right;

		float area = m_nodes_pool[index].aabb.getPerimeter();

		Collider2D::AABB combined = m_nodes_pool[index].aabb;
		combined.expand(leaf_aabb);
		float combined_area = combined.getPerimeter();

		float cost = 2.0f * combined_area;
		float inheritance_cost = 2.0f * (combined_area - area);

		float cost_left = 0.0f;
		{
			Collider2D::AABB aabb = leaf_aabb;
			aabb.expand(m_nodes_pool[left].aabb);
			if (m_nodes_pool[left].isLeaf())
				cost_left = aabb.getPerimeter() + inheritance_cost;
			else
				cost_left = (aabb.getPerimeter() - m_nodes_pool[left].aabb.getPerimeter()) + inheritance_cost;
		}

		float cost_right = 0.0f;
		{
			Collider2D::AABB aabb = leaf_aabb;
			aabb.expand(m_nodes_pool[right].aabb);
			if (m_nodes_pool[right].isLeaf())
				cost_right = aabb.getPerimeter() + inheritance_cost;
			else
				cost_right = (aabb.getPerimeter() - m_nodes_pool[right].aabb.getPerimeter()) + inheritance_cost;
		}

		if (cost < cost_left && cost < cost_right)
			break;

		index = (cost_left < cost_right) ? left : right;
	}

	int sibling    = index;
	int old_parent = m_nodes_pool[sibling].parent;
	int new_parent = allocateNode();

	m_nodes_pool[new_parent].parent = old_parent;
	m_nodes_pool[new_parent].aabb   = leaf_aabb;
	m_nodes_pool[new_parent].aabb.expand(m_nodes_pool[sibling].aabb);
	m_nodes_pool[new_parent].height = m_nodes_pool[sibling].height + 1;
	m_nodes_pool[new_parent].left   = sibling;
	m_nodes_pool[new_parent].right  = leaf_id;

	m_nodes_pool[sibling].parent = new_parent;
	m_nodes_pool[leaf_id].parent = new_parent;

	if (old_parent != -1)
	{
		if (m_nodes_pool[old_parent].left == sibling)
			m_nodes_pool[old_parent].left = new_parent;
		else
			m_nodes_pool[old_parent].right = new_parent;
	}
	else
	{
		m_root = new_parent;
	}

	index = m_nodes_pool[leaf_id].parent;
	while (index != -1)
	{
		index = balance(index);

		int left  = m_nodes_pool[index].left;
		int right = m_nodes_pool[index].right;

		m_nodes_pool[index].height = 1 + std::max(m_nodes_pool[left].height, m_nodes_pool[right].height);
		m_nodes_pool[index].aabb   = m_nodes_pool[left].aabb;
		m_nodes_pool[index].aabb.expand(m_nodes_pool[right].aabb);

		index = m_nodes_pool[index].parent;
	}
}

void BVH::removeLeaf(int leaf_id)
{
	if (leaf_id == m_root)
	{
		m_root = -1;
		return;
	}

	int parent       = m_nodes_pool[leaf_id].parent;
	int grand_parent = m_nodes_pool[parent].parent;
	int sibling      = (m_nodes_pool[parent].left == leaf_id)
		? m_nodes_pool[parent].right
		: m_nodes_pool[parent].left;

	if (grand_parent != -1)
	{
		if (m_nodes_pool[grand_parent].left == parent)
			m_nodes_pool[grand_parent].left = sibling;
		else
			m_nodes_pool[grand_parent].right = sibling;

		m_nodes_pool[sibling].parent = grand_parent;
		freeNode(parent);

		int index = grand_parent;
		while (index != -1)
		{
			index = balance(index);

			int left  = m_nodes_pool[index].left;
			int right = m_nodes_pool[index].right;

			m_nodes_pool[index].height = 1 + std::max(m_nodes_pool[left].height, m_nodes_pool[right].height);
			m_nodes_pool[index].aabb   = m_nodes_pool[left].aabb;
			m_nodes_pool[index].aabb.expand(m_nodes_pool[right].aabb);

			index = m_nodes_pool[index].parent;
		}
	}
	else
	{
		m_root = sibling;
		m_nodes_pool[sibling].parent = -1;
		freeNode(parent);
	}
}

int BVH::balance(int iA)
{
	Node& A = m_nodes_pool[iA];
	if (A.isLeaf() || A.height < 2)
		return iA;

	int iB = A.left;
	int iC = A.right;

	Node& B = m_nodes_pool[iB];
	Node& C = m_nodes_pool[iC];

	int balance_factor = C.height - B.height;

	if (balance_factor > 1)
	{
		int iF = C.left;
		int iG = C.right;
		Node& F = m_nodes_pool[iF];
		Node& G = m_nodes_pool[iG];

		C.left   = iA;
		C.parent = A.parent;
		A.parent = iC;

		if (C.parent != -1)
		{
			if (m_nodes_pool[C.parent].left == iA)
				m_nodes_pool[C.parent].left = iC;
			else
				m_nodes_pool[C.parent].right = iC;
		}
		else
		{
			m_root = iC;
		}

		if (F.height > G.height)
		{
			C.right  = iF;
			A.right  = iG;
			G.parent = iA;

			A.aabb = B.aabb;
			A.aabb.expand(G.aabb);
			C.aabb = A.aabb;
			C.aabb.expand(F.aabb);

			A.height = 1 + std::max(B.height, G.height);
			C.height = 1 + std::max(A.height, F.height);
		}
		else
		{
			C.right  = iG;
			A.right  = iF;
			F.parent = iA;

			A.aabb = B.aabb;
			A.aabb.expand(F.aabb);
			C.aabb = A.aabb;
			C.aabb.expand(G.aabb);

			A.height = 1 + std::max(B.height, F.height);
			C.height = 1 + std::max(A.height, G.height);
		}

		return iC;
	}

	if (balance_factor < -1)
	{
		int iD = B.left;
		int iE = B.right;
		Node& D = m_nodes_pool[iD];
		Node& E = m_nodes_pool[iE];

		B.left   = iA;
		B.parent = A.parent;
		A.parent = iB;

		if (B.parent != -1)
		{
			if (m_nodes_pool[B.parent].left == iA)
				m_nodes_pool[B.parent].left = iB;
			else
				m_nodes_pool[B.parent].right = iB;
		}
		else
		{
			m_root = iB;
		}

		if (D.height > E.height)
		{
			B.right  = iD;
			A.left   = iE;
			E.parent = iA;

			A.aabb = C.aabb;
			A.aabb.expand(E.aabb);
			B.aabb = A.aabb;
			B.aabb.expand(D.aabb);

			A.height = 1 + std::max(C.height, E.height);
			B.height = 1 + std::max(A.height, D.height);
		}
		else
		{
			B.right  = iE;
			A.left   = iD;
			D.parent = iA;

			A.aabb = C.aabb;
			A.aabb.expand(D.aabb);
			B.aabb = A.aabb;
			B.aabb.expand(E.aabb);

			A.height = 1 + std::max(C.height, D.height);
			B.height = 1 + std::max(A.height, E.height);
		}

		return iB;
	}

	return iA;
}


Collider2D::AABB BVH::makeFatAABB(const Collider2D::AABB& tight, mth::Vec2 displacement) const
{
	mth::Vec2 size = tight.getMax() - tight.getMin();
	mth::Vec2 margin(
		std::min(size.x * 0.3f, 1.5f),
		std::min(size.y * 0.3f, 1.5f)
	);

	mth::Vec2 min = tight.getMin() - margin;
	mth::Vec2 max = tight.getMax() + margin;

	mth::Vec2 d = displacement * 2.0f;
	if (d.x < 0.0f) min.x += d.x; else max.x += d.x;
	if (d.y < 0.0f) min.y += d.y; else max.y += d.y;

	return Collider2D::AABB(min, max);
}


void BVH::checkSelfCollisionsRecursive(int node_id)
{
	if (node_id == -1) return;
	const Node& node = m_nodes_pool[node_id];

	if (node.isLeaf()) return;

	checkSelfCollisionsRecursive(node.left);
	checkSelfCollisionsRecursive(node.right);

	checkCollisionsRecursive(node.left, node.right);
}

void BVH::checkCollisionsRecursive(int left_id, int right_id)
{
	if ((left_id == -1) || (right_id == -1)) return;
	const Node& left  = m_nodes_pool[left_id];
	const Node& right = m_nodes_pool[right_id];

	if (!left.aabb.checkCollision(right.aabb))
		return;

	if (left.isLeaf() && right.isLeaf())
	{
		PhysicsBody2D* a = left.body;
		PhysicsBody2D* b = right.body;
		if (a > b) std::swap(a, b);
		m_last_collisions.push_back({a, b});
		return;
	}

	if (left.isLeaf())
	{
		checkCollisionsRecursive(left_id, right.left);
		checkCollisionsRecursive(left_id, right.right);
		return;
	}

	if (right.isLeaf())
	{
		checkCollisionsRecursive(right_id, left.left);
		checkCollisionsRecursive(right_id, left.right);
		return;
	}

	checkCollisionsRecursive(left.left,  right.left);
	checkCollisionsRecursive(left.left,  right.right);
	checkCollisionsRecursive(left.right, right.left);
	checkCollisionsRecursive(left.right, right.right);
}

} //namespace eng::phy
