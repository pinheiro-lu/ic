#include <bits/stdc++.h>
using namespace std; using U=uint64_t;
// Exact branch-and-bound, no magnitude lower bound.
struct Entry{uint8_t low=0, exact=255,b=0;};
struct Search{
 unordered_map<U,Entry> memo; uint64_t visits=0;
 static constexpr int INF=100;
 int fixed(U t){int c=0;while(t>46){c+=1+(t%46!=0);t/=46;}return c;}
 int bounded(U t,int k){
  ++visits;
  if(k<0)return INF;
  if(t<=46)return 0;
  if(k==0)return INF;
  auto it=memo.find(t);
  if(it!=memo.end()){
   if(it->second.exact!=255)return it->second.exact<=k?it->second.exact:INF;
   if(k<it->second.low)return INF;
  }
  int best=INF, factor=0;
  int f=fixed(t);if(f<=k){best=f;factor=46;}
  #ifdef TWO_PASS
  for(int pass=0;pass<2;pass++)
  #endif
  for(U b=46;b>=2;b--){
   U q=t/b;int r=t%b!=0;
   #ifdef TWO_PASS
   if(r!=pass)continue;
   #endif
   int edge=1+r;
   int budget=min(k,best-1)-edge;
   if(budget<0)continue;
   int x=bounded(q,budget);
   if(x!=INF&&x+edge<best){best=x+edge;factor=b;}
  }
  auto &e=memo[t];
  if(best!=INF){e.exact=best;e.b=factor;}
  else e.low=max<int>(e.low,k+1);
  return best;
 }
 int dp(U t){if(t<=46)return 0;return bounded(t,fixed(t));}
 int factor(U t){assert(t>46);int x=dp(t);assert(x!=INF);return memo.at(t).b;}
};
struct Puzzle{string id; vector<U> starts,targets;U limit;};
string solve(const Puzzle &p, Search &s){
 auto begin=chrono::steady_clock::now();auto before_states=s.memo.size();auto before_visits=s.visits;
 array<U,48> regs{};copy(p.starts.begin(),p.starts.end(),regs.begin());
 set<U> remaining(p.targets.begin(),p.targets.end());for(auto x:p.starts)remaining.erase(x);
 vector<array<int,4>> program;
 auto emit=[&](int op,int a,int b,int dst){U x=regs[a],y=regs[b],z=0;assert(x&&y);if(op==0){assert(y<=p.limit&&x<=p.limit-y);z=x+y;}else if(op==1){assert(x<=p.limit/y);z=x*y;}else{assert(x%y==0);z=x/y;}assert(z>=1&&z<=p.limit);regs[dst]=z;remaining.erase(z);program.push_back({op,a,b,dst});};
 int setup=0, solved=0, cost=0;size_t max_new=0;uint64_t max_visits=0;
 if(!remaining.empty()){
  emit(2,0,0,0);
  int C=min<U>(46,p.limit);
  for(int c=2;c<=C&&!remaining.empty();++c)emit(0,c-2,0,c-1);
  setup=program.size();
  function<int(U)> build=[&](U t)->int{
   if(t<=46)return int(t)-1;
   int b=s.factor(t);assert(b>=2&&b<=46);int a=build(t/b);
   emit(1,a,b-1,47);if(t%b)emit(0,47,int(t%b)-1,47);return 47;
  };
  for(U t:p.targets)if(remaining.count(t)){
   size_t before=s.memo.size();auto v=s.visits;int n=s.dp(t);auto start=program.size();build(t);assert(program.size()-start==size_t(n));assert(!remaining.count(t));++solved;cost+=n;max_new=max(max_new,s.memo.size()-before);max_visits=max(max_visits,s.visits-v);
  }
 }
 assert(remaining.empty()&&program.size()<=4096);
 ostringstream o;o<<"{\"id\":\""<<p.id<<"\",\"states\":"<<s.memo.size()-before_states<<",\"global_states\":"<<s.memo.size()<<",\"visits\":"<<s.visits-before_visits<<",\"max_new_states\":"<<max_new<<",\"max_target_visits\":"<<max_visits<<",\"seconds\":"<<chrono::duration<double>(chrono::steady_clock::now()-begin).count()<<",\"setup\":"<<setup<<",\"targets_built\":"<<solved<<",\"cost\":"<<cost<<",\"program\":[";
 const char* names[]={"+","*","/"};for(size_t i=0;i<program.size();i++){if(i)o<<',';auto [op,a,b,c]=program[i];o<<"[\""<<names[op]<<"\","<<a<<','<<b<<','<<c<<']';}o<<"]}";return o.str();
}
int main(int argc,char**argv){
 int n;cin>>n;vector<Puzzle> p(n);for(auto &x:p){int a,b;cin>>x.id>>a>>b>>x.limit;x.starts.resize(a);x.targets.resize(b);for(auto &z:x.starts)cin>>z;for(auto &z:x.targets)cin>>z;sort(x.targets.begin(),x.targets.end());}
 Search s;
 for(const auto &x:p){cout<<solve(x,s)<<'\n'<<flush;}
}
