#include "world/ChunkWorld.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
namespace OurSonic {
namespace {
constexpr char Magic[4]={'O','S','C','N'}; constexpr std::uint32_t Version=1,MaxChunks=65536;
template<class T>bool writeValue(std::ostream& s,const T& v){s.write(reinterpret_cast<const char*>(&v),sizeof(T));return bool(s);}
template<class T>bool readValue(std::istream& s,T& v){s.read(reinterpret_cast<char*>(&v),sizeof(T));return bool(s);}
}
void ChunkWorld::clear(){chunks_.clear();}
void ChunkWorld::createDemoWorld(SDL_Renderer* r){clear();for(int cy=0;cy<2;++cy)for(int cx=0;cx<4;++cx){auto c=std::make_unique<Chunk>(cx*Chunk::Width,cy*Chunk::Height);
 for(int y=0;y<Chunk::Height;++y)for(int x=0;x<Chunk::Width;++x){int wx=cx*Chunk::Width+x,wy=cy*Chunk::Height+y,surface=230+int(22.0*std::sin(wx*.018));if(wy>=surface){bool top=wy<surface+5;c->setPixel(x,y,top?74:42,top?190:116,top?92:64);c->setCollision(x,y,true);}}
 c->upload(r);chunks_.push_back(std::move(c));}}
void ChunkWorld::render(SDL_Renderer* r,float x,float y,float z)const{for(auto& c:chunks_)c->render(r,x,y,z);}
Chunk* ChunkWorld::chunkAtWorldPosition(int x,int y){int cx=int(std::floor(double(x)/Chunk::Width))*Chunk::Width,cy=int(std::floor(double(y)/Chunk::Height))*Chunk::Height;for(auto& c:chunks_)if(c->worldX()==cx&&c->worldY()==cy)return c.get();return nullptr;}
const Chunk* ChunkWorld::chunkAtWorldPosition(int x,int y)const{int cx=int(std::floor(double(x)/Chunk::Width))*Chunk::Width,cy=int(std::floor(double(y)/Chunk::Height))*Chunk::Height;for(const auto& c:chunks_)if(c->worldX()==cx&&c->worldY()==cy)return c.get();return nullptr;}
Chunk& ChunkWorld::ensureChunkAt(int x,int y){if(auto* c=chunkAtWorldPosition(x,y))return *c;int cx=int(std::floor(double(x)/Chunk::Width))*Chunk::Width,cy=int(std::floor(double(y)/Chunk::Height))*Chunk::Height;chunks_.push_back(std::make_unique<Chunk>(cx,cy));return *chunks_.back();}
bool ChunkWorld::solidAt(int x,int y)const{int cx=int(std::floor(double(x)/Chunk::Width))*Chunk::Width,cy=int(std::floor(double(y)/Chunk::Height))*Chunk::Height;for(const auto& c:chunks_)if(c->worldX()==cx&&c->worldY()==cy)return c->isSolid(x-cx,y-cy);return false;}\nstd::uint8_t ChunkWorld::angleAt(int x,int y)const{int cx=int(std::floor(double(x)/Chunk::Width))*Chunk::Width,cy=int(std::floor(double(y)/Chunk::Height))*Chunk::Height;for(const auto& c:chunks_)if(c->worldX()==cx&&c->worldY()==cy)return c->angleAt(x-cx,y-cy);return 0;}\nbool ChunkWorld::save(const std::string& path)const{std::ofstream out(path,std::ios::binary|std::ios::trunc);if(!out)return false;out.write(Magic,4);if(!writeValue(out,Version))return false;auto count=static_cast<std::uint32_t>(chunks_.size());if(!writeValue(out,count))return false;
 for(const auto& c:chunks_){std::int32_t x=c->worldX(),y=c->worldY();if(!writeValue(out,x)||!writeValue(out,y))return false;out.write(reinterpret_cast<const char*>(c->pixels().data()),static_cast<std::streamsize>(c->pixels().size()));out.write(reinterpret_cast<const char*>(c->collision().data()),static_cast<std::streamsize>(c->collision().size()));out.write(reinterpret_cast<const char*>(c->angles().data()),static_cast<std::streamsize>(c->angles().size()));if(!out)return false;}return true;}
bool ChunkWorld::load(const std::string& path,SDL_Renderer* r){std::ifstream in(path,std::ios::binary);if(!in)return false;char m[4]{};in.read(m,4);if(!in||!std::equal(m,m+4,Magic))return false;std::uint32_t v=0,n=0;if(!readValue(in,v)||v!=Version||!readValue(in,n)||n>MaxChunks)return false;
 std::vector<std::unique_ptr<Chunk>> temp;temp.reserve(n);constexpr std::size_t pb=Chunk::Width*Chunk::Height*4,mb=Chunk::Width*Chunk::Height;
 for(std::uint32_t i=0;i<n;++i){std::int32_t x=0,y=0;if(!readValue(in,x)||!readValue(in,y)||x%Chunk::Width||y%Chunk::Height)return false;auto c=std::make_unique<Chunk>(x,y);std::vector<std::uint8_t> p(pb),col(mb),a(mb);in.read(reinterpret_cast<char*>(p.data()),pb);in.read(reinterpret_cast<char*>(col.data()),mb);in.read(reinterpret_cast<char*>(a.data()),mb);if(!in)return false;c->restoreData(p,col,a);c->upload(r);temp.push_back(std::move(c));}
 chunks_=std::move(temp);return true;}
}
