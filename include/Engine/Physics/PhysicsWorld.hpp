#ifndef PHYSICS_WORLD_CLASS_HEADER
#define PHYSICS_WORLD_CLASS_HEADER

#include <Engine/Export.hpp>
#include <Engine/Core/DoubleDispatchRegistry.hpp>
#include <Engine/Physics/2D/CollisionDetector2D.hpp>

#include <utility>
#include <vector>
#include <memory>

namespace eng::phy
{
	class PhysicsBody2D;

	class ENGINE_EXPORT PhysicsWorld
	{
	public:
		using Pair2D = std::pair<PhysicsBody2D*, PhysicsBody2D*>;
		using ResolveSignature = void(CollisionData&, double, PhysicsBody2D&, PhysicsBody2D&);

		struct Presets
		{
			unsigned int substeps_count = 4;
			unsigned int velocity_iterations = 6;
			unsigned int position_iterations = 8;
			float position_correction_factor = 0.5;
		};

		PhysicsWorld();

		template <class T, typename... Args>
		void setCollisionDetector(Args&&... args);

		void setFixedDelta(double delta) {m_fixed_delta = delta;}
		void setMaxStepsPerFrame(unsigned int steps) {m_max_steps_per_frame = steps;}
		void setPresets(const Presets& presets) {m_presets = presets;}

		void addBody(PhysicsBody2D& body);
		void removeBody(PhysicsBody2D& body);

		void update(double delta);
		void step(double delta);

	protected:
		double m_accumulator = 0;
		double m_fixed_delta = 1/50.0;
		unsigned int m_max_steps_per_frame = 1;
		Presets m_presets;
		std::vector<PhysicsBody2D*> m_bodies2d;
		std::unique_ptr<CollisionDetector2D> m_collision_detector;
		std::vector<Pair2D> m_previous_frame_bodies2d;

		bool m_in_step = false;
		std::vector<PhysicsBody2D*> m_pending_add;
		std::vector<PhysicsBody2D*> m_pending_remove;

		core::DoubleDispatchRegistry<PhysicsBody2D, ResolveSignature> m_vel_registry;
		core::DoubleDispatchRegistry<PhysicsBody2D, ResolveSignature> m_pos_registry;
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