#ifndef PHYSICS_BODY_2D_CLASS_HEADER
#define PHYSICS_BODY_2D_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/Collider2D.hpp>
#include <Engine/Core/TypeIdRegistry.hpp>
#include <Engine/Core/Node2D.hpp>

#include <memory>

namespace eng::phy
{
	class ENGINE_EXPORT PhysicsBody2D : public core::Node2D, public core::TypedObjectTemplate<PhysicsBody2D>
	{
	public:
		template<typename Derived>
		explicit PhysicsBody2D(std::in_place_type_t<Derived> tag) noexcept:
			core::TypedObjectTemplate<PhysicsBody2D>(tag)
		{}
		virtual ~PhysicsBody2D() = default;

		void setEnable(bool flag) {m_enabled = flag;}
		bool isEnable() {return m_enabled;}

		void setRestitution(float r) {m_restitution = r;}
		void setFriction(float f) {m_friction = f;}

		float getRestitution() const {return m_restitution;}
		float getFriction()    const {return m_friction;}

		template<typename T, typename... Args>
		T* setCollider(Args&&... args);

		Collider2D* getCollider() {return m_collider.get();}
		Collider2D::AABB getAABB() {return m_collider->getAABB();}

		virtual void integrateVel(double delta) {};
		virtual void integratePos(double delta) {};

		virtual void clearForces() {};

		virtual void onCollisionEnter(const CollisionData& data) {};
		virtual void onCollisionStay(const CollisionData& data) {};
		virtual void onCollisionExit(PhysicsBody2D& other) {};

	protected:
		bool m_enabled = true;
		float m_restitution = 0.9;
		float m_friction = 0.4;
		std::unique_ptr<Collider2D> m_collider;

		virtual void onColliderChanged() {}

		void computeTransform() override
		{
			core::Node2D::computeTransform();
			if (m_collider) m_collider->getLocalTransform();
		}
		void invalidateTransform() override
		{
			core::Node2D::invalidateTransform();
			if (m_collider) m_collider->invalidateAABB();
		}
	};

	template<typename T, typename... Args>
	T* PhysicsBody2D::setCollider(Args&&... args)
	{
		static_assert(std::is_base_of_v<Collider2D, T>);

		m_collider = std::make_unique<T>(std::forward<Args>(args)...);
		m_collider->setParent(this);
		onColliderChanged();

		return static_cast<T*>(m_collider.get());
	}
}

#endif //PHYSICS_BODY_2D_CLASS_HEADER