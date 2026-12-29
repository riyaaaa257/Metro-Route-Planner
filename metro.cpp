// Delhi Metro route planner: OOP graph + Dijkstra (no standard library, so it builds to WebAssembly)
#include "heap.h"
#define EXPORT extern "C" __attribute__((visibility("default")))

// line id: 0 Red, 1 Yellow, 2 Blue, 3 Violet, 4 Pink, 5 Magenta, 6 Green, 7 Grey, 8 Orange (Airport). Branches repeat the line id.
struct LineData { int id; const char *stops; };
static const LineData DATA[] = {
{0,"Shaheed Sthal (New Bus Adda);Hindon River;Arthala;Mohan Nagar;Shyam Park;Major Mohit Sharma Rajendra Nagar;Raj Bagh;Shaheed Nagar;Dilshad Garden;Jhilmil;Mansarovar Park;Shahdara;Welcome;Seelampur;Shastri Park;Kashmere Gate;Tis Hazari;Pul Bangash;Pratap Nagar;Shastri Nagar;Inder Lok;Kanhaiya Nagar;Keshav Puram;Netaji Subhash Place;Kohat Enclave;Pitampura;Rohini East;Rohini West;Rithala"},
{1,"Samaypur Badli;Rohini Sector 18-19;Haiderpur Badli Mor;Jahangirpuri;Adarsh Nagar;Azadpur;Model Town;GTB Nagar;Vishwavidyalaya;Vidhan Sabha;Civil Lines;Kashmere Gate;Chandni Chowk;Chawri Bazar;New Delhi;Rajiv Chowk;Patel Chowk;Central Secretariat;Udyog Bhawan;Lok Kalyan Marg;Jor Bagh;Dilli Haat - INA;AIIMS;Green Park;Hauz Khas;Malviya Nagar;Saket;Qutab Minar;Chhatarpur;Sultanpur;Ghitorni;Arjan Garh;Guru Dronacharya;Sikanderpur;MG Road;IFFCO Chowk;Millennium City Centre Gurugram"},
{2,"Dwarka Sector 21;Dwarka Sector 8;Dwarka Sector 9;Dwarka Sector 10;Dwarka Sector 11;Dwarka Sector 12;Dwarka Sector 13;Dwarka Sector 14;Dwarka;Dwarka Mor;Nawada;Uttam Nagar West;Uttam Nagar East;Janakpuri West;Janakpuri East;Tilak Nagar;Subhash Nagar;Tagore Garden;Rajouri Garden;Ramesh Nagar;Moti Nagar;Kirti Nagar;Shadipur;Patel Nagar;Rajendra Place;Karol Bagh;Jhandewalan;RK Ashram Marg;Rajiv Chowk;Barakhamba Road;Mandi House;Supreme Court;Indraprastha;Yamuna Bank;Akshardham;Mayur Vihar-I;Mayur Vihar Extension;New Ashok Nagar;Noida Sector 15;Noida Sector 16;Noida Sector 18;Botanical Garden;Golf Course;Noida City Centre;Noida Sector 34;Noida Sector 52;Noida Sector 61;Noida Sector 59;Noida Sector 62;Noida Electronic City"},
{3,"Kashmere Gate;Lal Qila;Jama Masjid;Delhi Gate;ITO;Mandi House;Janpath;Central Secretariat;Khan Market;JLN Stadium;Jangpura;Lajpat Nagar;Moolchand;Kailash Colony;Nehru Place;Kalkaji Mandir;Govindpuri;Harkesh Nagar Okhla;Jasola Apollo;Sarita Vihar;Mohan Estate;Tughlakabad Station;Badarpur Border;Sarai;NHPC Chowk;Mewala Maharajpur;Sector 28;Badkal Mor;Old Faridabad;Neelam Chowk Ajronda;Bata Chowk;Escorts Mujesar;Sant Surdas (Sihi);Raja Nahar Singh"},
{2,"Yamuna Bank;Laxmi Nagar;Nirman Vihar;Preet Vihar;Karkarduma;Anand Vihar ISBT;Kaushambi;Vaishali"},
{4,"Majlis Park;Azadpur;Shalimar Bagh;Netaji Subhash Place;Shakurpur;Punjabi Bagh West;ESI Hospital;Rajouri Garden;Mayapuri;Naraina Vihar;Delhi Cantt;Durgabai Deshmukh South Campus;Moti Bagh;Bhikaji Cama Place;Sarojini Nagar;Dilli Haat - INA;South Extension;Lajpat Nagar;Vinobapuri;Ashram;Sarai Kale Khan - Nizamuddin;Mayur Vihar-I;Mayur Vihar Pocket 1;Trilokpuri - Sanjay Lake;East Vinod Nagar;Mandawali - West Vinod Nagar;IP Extension;Anand Vihar ISBT;Karkarduma;Karkarduma Court;Krishna Nagar;East Azad Nagar;Welcome;Jaffrabad;Maujpur - Babarpur;Yamuna Vihar;Bhajanpura;Khajuri Khas;Nanaksar - Sonia Vihar;Soorghat;Jagatpur Village;Jharoda Majra;Burari;Majlis Park"},
{4,"Maujpur - Babarpur;Gokulpuri;Johri Enclave;Shiv Vihar"},
{5,"Krishna Park Extension;Janakpuri West;Dabri Mor;Dashrathpuri;Palam;Sadar Bazaar Cantonment;Terminal 1 IGI Airport;Shankar Vihar;Vasant Vihar;Munirka;RK Puram;IIT;Hauz Khas;Panchsheel Park;Chirag Delhi;Greater Kailash;Nehru Enclave;Kalkaji Mandir;Okhla NSIC;Sukhdev Vihar;Jamia Millia Islamia;Okhla Vihar;Jasola Vihar Shaheen Bagh;Kalindi Kunj;Okhla Bird Sanctuary;Botanical Garden"},
{5,"Majlis Park;Bhalaswa;Haiderpur Badli Mor;Haiderpur Village;Prashant Vihar;Madhuban Chowk;Deepali Chowk"},
{6,"Inder Lok;Ashok Park Main;Punjabi Bagh;Shivaji Park;Madipur;Paschim Vihar East;Paschim Vihar West;Peeragarhi;Udyog Nagar;Maharaja Surajmal Stadium;Nangloi;Nangloi Railway Station;Rajdhani Park;Mundka;Mundka Industrial Area;Ghevra Metro Station;Tikri Kalan;Tikri Border;Pandit Shree Ram Sharma;Bahadurgarh City;Brigadier Hoshiar Singh"},
{6,"Kirti Nagar;Satguru Ram Singh Marg;Ashok Park Main"},
{7,"Dwarka;Nangli;Najafgarh;Dhansa Bus Stand"},
{8,"New Delhi;Shivaji Stadium;Dhaula Kuan;Delhi Aerocity;IGI Airport Terminal 3;Dwarka Sector 21;Yashobhoomi Dwarka Sector 25"}};

static bool same(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }

class Graph {
public:
    static const int MAX = 420, DEG = 8;
    char names[MAX][48];
    int stations = 0, nodes = 0;
    int station[MAX], line[MAX], adj[MAX][DEG], deg[MAX];

    void build() {
        for (const LineData &d : DATA) {
            const char *p = d.stops; int prev = -1;
            while (*p) {
                char name[48]; int n = 0;
                while (*p && *p != ';') name[n++] = *p++;
                name[n] = 0; if (*p) p++;
                int node = nodeFor(stationFor(name), d.id);
                if (prev >= 0) { link(prev, node); link(node, prev); }
                prev = node;
            }
        }
        walk("Punjabi Bagh", "Punjabi Bagh West");
    }
private:
    void walk(const char *x, const char *y) {
        int a = stationFor(x), b = stationFor(y);
        for (int i = 0; i < nodes; i++) for (int j = 0; j < nodes; j++)
            if (station[i] == a && station[j] == b) { link(i, j); link(j, i); }
    }
    int stationFor(const char *s) {
        for (int i = 0; i < stations; i++) if (same(names[i], s)) return i;
        int k = 0; while (s[k]) { names[stations][k] = s[k]; k++; }
        names[stations][k] = 0; return stations++;
    }
    int nodeFor(int s, int l) {           // one node per (station, line)
        for (int i = 0; i < nodes; i++) if (station[i] == s && line[i] == l) return i;
        station[nodes] = s; line[nodes] = l; deg[nodes] = 0;
        for (int i = 0; i < nodes; i++) if (station[i] == s) { link(i, nodes); link(nodes, i); }
        return nodes++;
    }
    void link(int a, int b) { if (deg[a] < DEG) adj[a][deg[a]++] = b; }
};

class Router {
    const Graph &g; Heap heap; int dist[Graph::MAX], parent[Graph::MAX];
public:
    char out[9000]; int len = 0;
    Router(const Graph &graph) : g(graph) {}
    // mode 0: fastest, mode 1: fewest changes
    void find(int from, int to, int mode) {
        heap.n = 0; len = 0; out[0] = 0;
        for (int i = 0; i < g.nodes; i++) {
            dist[i] = 1 << 30; parent[i] = -1;
            if (g.station[i] == from) { dist[i] = 0; heap_push(&heap, 0, i); }
        }
        int end = -1;
        while (heap.n) {
            Item it = heap_pop(&heap); int u = it.node;
            if (it.cost > dist[u]) continue;
            if (g.station[u] == to) { end = u; break; }
            for (int k = 0; k < g.deg[u]; k++) {
                int v = g.adj[u][k];
                bool change = g.station[u] == g.station[v] || g.line[u] != g.line[v];
                int c = dist[u] + (change ? (mode ? 1000 : 5) : 2);
                if (c < dist[v]) { dist[v] = c; parent[v] = u; heap_push(&heap, c, v); }
            }
        }
        if (end < 0) return;
        int path[Graph::MAX], n = 0;
        for (int u = end; u >= 0; u = parent[u]) path[n++] = u;
        while (n--) {                      // output rows: line id, station name
            out[len++] = '0' + g.line[path[n]];
            for (const char *s = g.names[g.station[path[n]]]; *s; s++) out[len++] = *s;
            out[len++] = '\n';
        }
        out[len] = 0;
    }
};

static Graph graph;
static Router router(graph);
EXPORT int init() { if (!graph.nodes) graph.build(); return graph.stations; }
EXPORT const char *stationName(int i) { return graph.names[i]; }
EXPORT const char *route(int a, int b, int mode) { router.find(a, b, mode); return router.out; }
extern "C" void *memset(void *d, int c, unsigned long n) { char *p = (char*)d; while (n--) *p++ = c; return d; }
extern "C" void *memcpy(void *d, const void *s, unsigned long n) { char *p = (char*)d; const char *q = (const char*)s; while (n--) *p++ = *q++; return d; }
