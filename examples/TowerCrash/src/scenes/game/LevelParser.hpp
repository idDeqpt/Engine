#ifndef LEVEL_PARSER_CLASS_HEADER
#define LEVEL_PARSER_CLASS_HEADER

#include <Engine/Core/Logger.hpp>

#include <utility>
#include <fstream>
#include <sstream>
#include <vector>
#include <memory>

class LevelParser
{
public:
	struct ShapeData
	{
		char type;

		virtual ~ShapeData() = default;
		virtual float area() = 0;
	};

	struct RectData : public ShapeData
	{
		float width;
		float height;

		float area() override {return width*height;}
	};

	struct CircleData : public ShapeData
	{
		float radius;

		float area() override {return 3.1415*radius*radius;}
	};

	struct ObjectData
	{
		char material;
		float x = 0;
		float y = 0;
		float angle = 0;
		std::unique_ptr<ShapeData> shape;
	};

    LevelParser() = default;

    bool parse(const std::string& path)
    {
        std::ifstream file;
        file.open(path);
		if (file.is_open())
		{
			std::string line;
			while (std::getline(file, line))
			{
				if (line.empty() || line[0] == '#') continue;

				std::istringstream iss(line);
				ObjectData obj;

				if (parseBody(iss, obj) && parseShape(iss, obj))
					m_objects.push_back(std::move(obj));
				else
					eng::core::Logger::error(eng::core::String("read error"));
			}
            return true;
		}
		else
			eng::core::Logger::error(eng::core::String("open error"));
        return false;
    }

    const std::vector<ObjectData>& getObjects()
    {
        return m_objects;
    }


protected:
    std::vector<ObjectData> m_objects;

	bool parseBody(std::istringstream& iss, ObjectData& data)
	{
		if (iss >> data.material >> data.x >> data.y >> data.angle)
			return true;
		eng::core::Logger::error(eng::core::String("read body error"));
		return false;
	}

	bool parseShape(std::istringstream& iss, ObjectData& data)
	{
		char type;
		if (iss >> type)
		{
			if (type == 'r')
			{
				data.shape = std::make_unique<RectData>();
				data.shape->type = type;
				auto sh = static_cast<RectData*>(data.shape.get());
				if (iss >> sh->width >> sh->height)
					return true;
				eng::core::Logger::error(eng::core::String("read rect error"));
				return false;
			}
			else if (type == 'c')
			{
				data.shape = std::make_unique<CircleData>();
				data.shape->type = type;
				auto sh = static_cast<CircleData*>(data.shape.get());
				if (iss >> sh->radius)
					return true;
				eng::core::Logger::error(eng::core::String("read circle error"));
				return false;
			}
		}
		eng::core::Logger::error(eng::core::String("read shape error"));
		return false;
	}
};

#endif //LEVEL_PARSER_CLASS_HEADER