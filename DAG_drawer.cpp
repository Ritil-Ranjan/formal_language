#include <bits/stdc++.h>
using namespace std;

struct NormalNode {
    string name;
};

struct InvisibleNode {
    string name;              // label like x, y
    string target;            // normal node name
    set<string> parents;      // incoming nodes
};

map<string, NormalNode> normal_nodes;
vector<InvisibleNode> invisible_nodes;

string DOT_FILE = "graph.dot";
string PNG_FILE = "graph.png";
string SAVE_FILE = "graph.save";

bool normal_exists(const string& n) {
    return normal_nodes.count(n);
}

bool has_invisible_parent(const string& n) {
    for (auto& inv : invisible_nodes)
        if (inv.target == n) return true;
    return false;
}

InvisibleNode* invisible_parent_of(const string& n) {
    for (auto& inv : invisible_nodes)
        if (inv.target == n) return &inv;
    return nullptr;
}

void draw_graph() {
    ofstream dot(DOT_FILE);
    dot << "digraph G {\n";
    dot << "rankdir=TB;\n";
    dot << "node [fontname=\"Helvetica\"];\n";

    for (auto& [_, n] : normal_nodes) {
        dot << n.name << " [shape=ellipse, color=red, penwidth=2];\n";
    }

    int idx = 0;
    for (auto& inv : invisible_nodes) {
        string inv_id = "inv_" + to_string(idx++);
        dot << inv_id << " [shape=point, width=0.01, label=\"\"];\n";

        for (auto& p : inv.parents)
            dot << p << " -> " << inv_id << ";\n";

        dot << inv_id << " -> " << inv.target << ";\n";
    }

    dot << "}\n";
    dot.close();

    system(("dot -Tpng " + DOT_FILE + " -o " + PNG_FILE).c_str());
}

void save_graph() {
    ofstream f(SAVE_FILE);
    for (auto& [n, _] : normal_nodes)
        f << "N " << n << "\n";

    for (auto& inv : invisible_nodes) {
        f << "I " << inv.name << " " << inv.target;
        for (auto& p : inv.parents) f << " " << p;
        f << "\n";
    }
    f.close();
}

void load_graph() {
    normal_nodes.clear();
    invisible_nodes.clear();

    ifstream f(SAVE_FILE);
    string t;
    while (f >> t) {
        if (t == "N") {
            string n; f >> n;
            normal_nodes[n] = {n};
        } else {
            InvisibleNode inv;
            f >> inv.name >> inv.target;
            string p;
            getline(f, p);
            stringstream ss(p);
            while (ss >> p) inv.parents.insert(p);
            invisible_nodes.push_back(inv);
        }
    }
}

void collapse(const string& A) {
    if (!normal_exists(A)) {
        cout << "Error: node does not exist\n";
        return;
    }

    InvisibleNode* inv = invisible_parent_of(A);
    if (!inv) return;

    set<string> new_parents;
    queue<string> q;
    for (auto& p : inv->parents) q.push(p);

    while (!q.empty()) {
        string x = q.front(); q.pop();
        InvisibleNode* parent_inv = invisible_parent_of(x);
        if (parent_inv) {
            for (auto& pp : parent_inv->parents) q.push(pp);
        } else {
            new_parents.insert(x);
        }
    }

    invisible_nodes.erase(remove_if(invisible_nodes.begin(), invisible_nodes.end(),
        [&](auto& i){ return i.target == A; }), invisible_nodes.end());

    InvisibleNode c;
    c.name = "collapse";
    c.target = A;
    c.parents = new_parents;
    invisible_nodes.push_back(c);
}

int main() {
    draw_graph();

    while (true) {
        cout << "> ";
        string line;
        getline(cin, line);
        stringstream ss(line);

        string cmd;
        ss >> cmd;

        if (cmd == "create") {
            string a; ss >> a;
            if (!ss) {
                cout << "Invalid input\n";
                continue;
            }

            string next;
            if (!(ss >> next)) {
                if (normal_exists(a)) {
                    cout << "Name already exists\n";
                    continue;
                }
                normal_nodes[a] = {a};
            } else {
                string X = next;
                vector<string> parents;
                string p;
                while (ss >> p) parents.push_back(p);

                if (!normal_exists(X)) {
                    cout << "Target does not exist\n";
                    continue;
                }
                if (has_invisible_parent(X)) {
                    cout << "Target already has invisible parent\n";
                    continue;
                }
                for (auto& q : parents)
                    if (!normal_exists(q)) {
                        cout << "Parent missing\n";
                        goto skip;
                    }

                InvisibleNode inv;
                inv.name = a;
                inv.target = X;
                for (auto& q : parents) inv.parents.insert(q);
                invisible_nodes.push_back(inv);
            }
        skip:;
        }

        else if (cmd == "rename") {
            string A, B;
            ss >> A >> B;
            if (!normal_exists(A) || normal_exists(B)) {
                cout << "Invalid rename\n";
                continue;
            }
            normal_nodes[B] = {B};
            normal_nodes.erase(A);
            for (auto& inv : invisible_nodes) {
                if (inv.target == A) inv.target = B;
                if (inv.parents.erase(A)) inv.parents.insert(B);
            }
        }

        else if (cmd == "convert") {
            string A, y;
            ss >> A >> y;
            if (!normal_exists(A)) {
                cout << "No such node\n";
                continue;
            }
            InvisibleNode inv;
            inv.name = y;
            inv.target = A;
            invisible_nodes.push_back(inv);
            normal_nodes.erase(A);
        }

        else if (cmd == "collapse") {
            string A; ss >> A;
            collapse(A);
        }

        else if (cmd == "save") save_graph();
        else if (cmd == "load") load_graph();
        else if (cmd == "exit") break;
        else cout << "Invalid command\n";

        draw_graph();
    }
}