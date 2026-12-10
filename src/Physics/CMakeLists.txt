engine_add_submodule(EnginePhysics Engine::Physics)

find_package(Threads REQUIRED)

target_sources(EnginePhysics PRIVATE
	PhysicsWorld.cpp
	2D/BVH.cpp
	2D/BVHNode.cpp
	2D/CircleCollider2D.cpp
	2D/Collider2D.cpp
	2D/CollisionData.cpp
	2D/CollisionDetector2D.cpp
	2D/RectangleCollider2D.cpp
	2D/RigidBody2D.cpp
	2D/SimpleCollisionDetectors2D.cpp
	2D/StaticBody2D.cpp
)

target_link_libraries(EnginePhysics
	PUBLIC
		Engine::Core
	PRIVATE
		Threads::Threads
)
