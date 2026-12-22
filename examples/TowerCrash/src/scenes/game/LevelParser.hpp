#ifndef LEVEL_PARSER_CLASS_HEADER
#define LEVEL_PARSER_CLASS_HEADER

#include <Engine/Core/Logger.hpp>

#include <utility>
#include <fstream>
#include <sstream>
#include <variant>
#include <vector>

namespace Parse
{
	struct RectData
	{
		float width  = 0;
		float height = 0;

		float area() const {return width*height;}
	};

	struct CircleData
	{
		float radius = 0;

		float area() const {return 3.1415*radius*radius;}
	};

	using ShapeData = std::variant<RectData, CircleData>;

	struct ObjectData
	{
		char material = 0;
		float x = 0;
		float y = 0;
		float angle = 0;
		ShapeData shape;

		float area() const
		{
			return std::visit([](const auto& s) { return s.area(); }, shape);
		}
	};
}

class LevelParser
{
public:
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
				Parse::ObjectData obj;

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

	const std::vector<Parse::ObjectData>& getObjects() const
	{
		return m_objects;
	}


protected:
	std::vector<Parse::ObjectData> m_objects;

	bool parseBody(std::istringstream& iss, Parse::ObjectData& data) const
	{
		if (iss >> data.material >> data.x >> data.y >> data.angle)
			return true;
		eng::core::Logger::error(eng::core::String("read body error"));
		return false;
	}

	bool parseShape(std::istringstream& iss, Parse::ObjectData& data) const
	{
		char type;
		if (iss >> type)
		{
			if (type == 'r')
			{
				Parse::RectData shape;
				if (iss >> shape.width >> shape.height)
				{
					data.shape = shape;
					return true;
				}
				eng::core::Logger::error(eng::core::String("read rect error"));
				return false;
			}
			else if (type == 'c')
			{
				Parse::CircleData shape;
				if (iss >> shape.radius)
				{
					data.shape = shape;
					return true;
				}
				eng::core::Logger::error(eng::core::String("read circle error"));
				return false;
			}
		}
		eng::core::Logger::error(eng::core::String("read shape error"));
		return false;
	}
};

#endif //LEVEL_PARSER_CLASS_HEADER