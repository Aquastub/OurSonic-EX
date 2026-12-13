#pragma once
#include "world/Chunk.hpp"
#include <memory>
#include <string>
#include <vector>
namespace OurSonic {
class ChunkWorld {
public:
 void clear(); void createDemoWorld(SDL_Renderer*); void render(SDL_Renderer*,float,float,float)const;
 Chunk* chunkAtWorldPosition(int,int); const Chunk* chunkAtWorldPosition(int,int)const;
 Chunk& ensureChunkAt(int,int);\n [[nodiscard]] bool solidAt(int,int)const;\n [[nodiscard]] std::uint8_t angleAt(int,int)const;\n bool save(const std::string&)const; bool load(const std::string&,SDL_Renderer*);
 [[nodiscard]] std::size_t chunkCount()const{return chunks_.size();}
private: std::vector<std::unique_ptr<Chunk>> chunks_;
};
}
