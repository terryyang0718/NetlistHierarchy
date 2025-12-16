#include <bits/stdc++.h>
using namespace std;

void remove_comments(string &line, bool &in_block) {
  string out;
  bool in_string = 0;

  for(size_t i = 0; i < line.size(); i++) {
    if(in_block) {
      if(i + 1 < line.size() && line[i] == '*' && line[i + 1] == '/') {
        in_block = 0;
        i++;
      }
      continue;
    }

    if(line[i] == '"' && (i == 0 || line[i - 1] != '\\')) {
      in_string = !in_string;
      out += line[i];
      continue;
    }

    if(!in_string && i + 1 < line.size() && line[i] == '/' && line[i + 1] == '*') {
      in_block = 1;
      i++;
      continue;
    }

    if(!in_string && i + 1 < line.size() && line[i] == '/' && line[i + 1] == '/')
      break;

    out += line[i];
  }

  size_t end = out.size();
  while(end > 0 && isspace(out[end - 1]))
    end--;
  out.resize(end);

  line = out;
}

bool contains(const string &s, const string &key) {
  return s.find(key) != string::npos;
}

void split_words(vector<string> &out, const string &s) {
  out.clear();
  stringstream ss(s);
  string w;
  while(ss >> w)
    out.push_back(w);
}

void replace_all(string &s, const string &from, const string &to) {
  if(from.empty()) return;

  size_t pos = 0;
  while((pos = s.find(from, pos)) != string::npos) {
    s.replace(pos, from.length(), to);
    pos += to.length();
  }
}

bool extract_between(string &out, const string &src,
                     const string &left, const string &right) {
  size_t p0 = src.find(left);
  if(p0 == string::npos) return false;

  p0 += left.size();
  size_t p1 = src.find(right, p0);
  if(p1 == string::npos) return false;

  out = src.substr(p0, p1 - p0);
  return true;
}

bool pick_word(string &out, const string &s, int index) {
  stringstream ss(s);
  string w;
  int i = 0;
  while(ss >> w) {
    if(i == index) {
      out = w;
      return true;
    }
    i++;
  }
  return false;
}

int main(int argc, char *argv[]) {
  cin.tie(0);
  ios::sync_with_stdio(0);

  if(argv[1] == NULL || argv[2] == NULL) {
    cout << "Error: deposit top netlist library ..." << endl;
    return 0;
  }

  vector<string> libs;
  int p = 3;
  while(argv[p] != NULL) {
    libs.push_back(argv[p]);
    p++;
  }

  vector<string> name;
  vector<string> prt;

  for(int i = 0; i < libs.size(); i++) {
    ifstream fr(libs[i].c_str());
    if(!fr) cout << "error" << endl;
    else {
      string line;
      bool ok_kill = 0;
      while(!fr.eof()) {
        getline(fr, line);
        remove_comments(line, ok_kill);
        if(line.empty()) continue;

        if(line.find("module") == 0) {
          string tmp_name;
          if(!pick_word(tmp_name, line, 1)) continue;
          name.push_back(tmp_name);

          string tmp;
          if(!extract_between(tmp, line, "(", ");")) continue;
          replace_all(tmp, ",", " ");

          vector<string> tmps;
          split_words(tmps, tmp);
          string tt;
          for(int i = 0; i < tmps.size(); i++) {
            if(tmps[i].find("Q") != string::npos) {
              tt += tmps[i];
              tt += " ";
            }
          }
          prt.push_back(tt);
        }
      }
      fr.close();
    }
  }

  map<string, string> name2prt;
  for(int i = 0; i < name.size(); i++)
    name2prt[name[i]] = prt[i];

  string file = argv[2];
  string top = argv[1];

  vector<string> pp;
  ifstream fr1(file.c_str());
  if(!fr1) cout << "error" << endl;
  else {
    string line;
    bool ok_kill_1 = 0;
    while(!fr1.eof()) {
      getline(fr1, line);
      remove_comments(line, ok_kill_1);
      if(line.empty()) continue;
      pp.push_back(line);
    }
    fr1.close();
  }

  int step = 0;
  string tmp;
  vector<string> pps;
  for(int i = 0; i < pp.size(); i++) {
    if(step == 0) {
      if(pp[i].find("module") == 0 && contains(pp[i], ";")) {
        pps.push_back(pp[i]);
        step = 1;
      } else if(pp[i].find("module") == 0) {
        tmp += pp[i];
        step = 2;
      }
    } else if(step == 1) {
      if(pp[i].find("endmodule") == 0) {
        pps.push_back(pp[i]);
        step = 0;
        continue;
      }
      tmp += pp[i];
      if(contains(pp[i], ";")) {
        pps.push_back(tmp);
        tmp.clear();
      }
    } else if(step == 2) {
      tmp += pp[i];
      if(contains(pp[i], ";")) {
        pps.push_back(tmp);
        tmp.clear();
        step = 1;
      }
    }
  }

  vector<string> father, module, inst;
  string fa, mi;
  int step_1 = 0;

  for(int i = 0; i < pps.size(); i++) {
    if(step_1 == 0) {
      if(pps[i].find("module") == 0) {
        fa.assign(pps[i], 7, pps[i].find("(") - 7);
        step_1 = 1;
      }
    } else {
      if(pps[i].find("endmodule") == 0) {
        fa.clear();
        mi.clear();
        step_1 = 0;
        continue;
      }

      string tt;
      if(!pick_word(tt, pps[i], 0)) continue;
      if(contains(tt, "assign") || contains(tt, "wire") ||
         contains(tt, "output") || contains(tt, "input"))
        continue;

      mi.assign(pps[i], 0, pps[i].find("("));

      string a0 = fa, a1, a2;
      if(!pick_word(a1, mi, 0)) continue;
      if(!pick_word(a2, mi, 1)) continue;

      replace_all(a0, " ", "");
      replace_all(a0, "\t", "");
      replace_all(a1, " ", "");
      replace_all(a1, "\t", "");
      replace_all(a2, " ", "");
      replace_all(a2, "\t", "");

      father.push_back(a0);
      module.push_back(a1);
      inst.push_back(a2);
    }
  }

  father.push_back(top);
  module.push_back(top);
  inst.push_back(top);

  set<string> grp_set;
  vector<string> grp;
  for(int i = 0; i < father.size(); i++) {
    if(grp_set.insert(father[i]).second)
      grp.push_back(father[i]);
  }

  vector<int> grp_nums(grp.size());
  iota(grp_nums.begin(), grp_nums.end(), 0);

  vector<int> father_nums(father.size());
  for(int i = 0; i < father.size(); i++)
    father_nums[i] = find(grp.begin(), grp.end(), father[i]) - grp.begin();

  vector<bool> leaf(module.size(), 0);
  for(int i = 0; i < module.size(); i++)
    for(int j = 0; j < name.size(); j++)
      if(module[i] == name[j]) leaf[i] = 1;

  vector<int> module_nums;
  int cnt = 0;
  for(int i = 0; i < module.size(); i++)
    module_nums.push_back(father_nums.size() + cnt++);

  for(int i = 0; i < module.size(); i++) {
    if(!leaf[i]) {
      bool ok = 0;
      for(int j = 0; j < grp.size(); j++) {
        if(module[i] == grp[j]) {
          module_nums[i] = grp_nums[j];
          ok = 1;
          break;
        }
      }
      if(!ok) leaf[i] = 1;
    }
  }

  map<int, string> nums2inst, nums2module;
  for(int i = 0; i < module_nums.size(); i++) {
    nums2module[module_nums[i]] = module[i];
    nums2inst[module_nums[i]] = inst[i];
  }

  map<int, int> ff;
  for(int i = 0; i < module_nums.size(); i++)
    ff[module_nums[i]] = father_nums[i];

  for(int i = 0; i < module.size(); i++) {
    if(!leaf[i]) continue;

    string last = nums2module[module_nums[i]];
    if(name2prt[last].empty()) continue;

    stack<int> ss;
    int x = module_nums[i];
    while(ff[x] != x) {
      ss.push(x);
      x = ff[x];
    }
    if(ss.empty()) continue;

    vector<int> vv;
    while(!ss.empty()) {
      vv.push_back(ss.top());
      ss.pop();
    }

    vector<string> tmps;
    split_words(tmps, name2prt[last]);

    for(int j = 0; j < tmps.size(); j++) {
      cout << top << ".";
      for(int k = 0; k < vv.size(); k++)
        cout << nums2inst[vv[k]] << ".";
      cout << tmps[j] << endl;
    }
  }

  return 0;
}
