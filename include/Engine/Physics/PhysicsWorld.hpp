#ifndef PHYSICS_WORLD_CLASS_HEADER
#define PHYSICS_WORLD_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/DoubleDispatchRegistry.hpp>
#include <Engine/Physics/2D/CollisionData.hpp>
#include <Engine/Physics/2D/CollisionDetector2D.hpp>

#include <vector>
#include <memory>

namespace eng::phy
{
	class PhysicsBody2D;

	class ENGINE_EXPORT PhysicsWorld
	{
	public:
		using WarmResolveSignature = void(CollisionData&);
		using VelResolveSignature  = void(CollisionData&, double, bool);
		using PosResolveSignature  = void(CollisionData&, double);

		struct Presets
		{
			unsigned int substeps_count = 4;
			unsigned int velocity_iterations = 6;
			unsigned int position_iterations = 8;
			float position_correction_factor = 0.5;
			float warm_starting_factor = 0.85;
		};

		PhysicsWorld();

		template <class T, typename... Args>
		void setCollisionDetector(Args&&... args);

		void setPresets(const Presets& presets) {m_presets = presets;}

		void addBody(PhysicsBody2D& body);
		void removeBody(PhysicsBody2D& body);

		void step(double delta);

	protected:
		Presets m_presets;
		std::vector<PhysicsBody2D*> m_bodies2d;
		std::unique_ptr<CollisionDetector2D> m_collision_detector;
		std::vector<CollisionData> m_previous_frame_collisions;
		std::vector<CollisionData> m_substep_impulse_cache;

		bool m_in_step = false;
		std::vector<PhysicsBody2D*> m_pending_add;
		std::vector<PhysicsBody2D*> m_pending_remove;

		core::DoubleDispatchRegistry<PhysicsBody2D, WarmResolveSignature> m_warm_registry;
		core::DoubleDispatchRegistry<PhysicsBody2D, VelResolveSignature> m_vel_registry;
		core::DoubleDispatchRegistry<PhysicsBody2D, PosResolveSignature> m_pos_registry;
		CollisionDetector2D::CollisionRegistry m_col_registry;
	};

	template <class T, typename... Args>
	void PhysicsWorld::setCollisionDetector(Args&&... args)
	{
		static_assert(std::is_base_of_v<CollisionDetector2D, T>, "T must be derived from CollisionDetector2D");
		m_collision_detector = std::make_unique<T>(m_col_registry, std::forward<Args>(args)...);
	}
}

#endif //PHYSICS_WORLD_CLASS_HEADER