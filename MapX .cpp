// ============MapX===== [MEMBER 1] START ====Graph and Map Data collection in 1st part============
#include <iostream>
#include <string>
#include <limits>
#include <ctime>
using namespace std;

const int N = 16;
const int INF = 99999;

string graph[N] = {
    "Mirpur 10", "Mirpur 1", "Agargaon", "Farmgate",
    "Karwan Bazar", "Shahbagh", "Uttara", "Mohakhali",
    "Paltan", "Motijheel", "Gulshan 1", "Banani",
    "Dhanmondi", "Bijoy Sarani", "Kamalapur", "Rampura"
};

// ---- time slots ----
// 0 = Morning (05:00-11:59), 1 = Evening (12:00-20:59), 2 = Night (21:00-04:59)
const int SLOTS = 3;
string slotName[SLOTS] = { "Morning", "Evening", "Night" };

// jam level: 1 = free, 2 = moderate, 3 = heavy, 4 = standstill
string jamName[5] = { "", "Free", "Moderate", "Heavy", "Standstill" };
// road e koto minute lage per km (jam level onujayi)
int minPerKm[5] = { 0, 2, 3, 5, 8 };

// metro: jam er upor depend kore na, kintu shudhu service time e cholbe
const int METRO_MIN_PER_KM = 2;
const int METRO_START = 7;   // 07:00  (assumption, real schedule change hote pare)
const int METRO_END = 21;    // 21:00

int r[N][N];            // r for road distance (km), 0 mane road nai
int jm[SLOTS][N][N];    // jm for jam level of that road in that time slot
int mt[N][N];           // mt for metro distance (km), 0 mane metro nai

int d[N];               // d for time cost (minute)
int dk[N];              // dk for total km
int p[N];               // p for previous location
int pm[N];              // pm for previous leg mode: 0 = road, 1 = metro
bool done[N];

// manual time (jodi user real time na chay)
bool manualTime = false;
int manualHour = 0, manualMin = 0;

void roadadd(int a, int b, int km, int jMorning, int jEvening, int jNight) {
    r[a][b] = km;  r[b][a] = km;
    jm[0][a][b] = jm[0][b][a] = jMorning;
    jm[1][a][b] = jm[1][b][a] = jEvening;
    jm[2][a][b] = jm[2][b][a] = jNight;
}

void metroadd(int a, int b, int km) {
    mt[a][b] = km;
    mt[b][a] = km;
}

void setMapinfo() {
    // roadadd(from, to, km, morning jam, evening jam, night jam)
    roadadd(0, 1, 3, 2, 3, 1);      // Mirpur 10 - Mirpur 1
    roadadd(0, 2, 4, 3, 3, 1);      // Mirpur 10 - Agargaon
    roadadd(0, 6, 8, 3, 4, 1);      // Mirpur 10 - Uttara
    roadadd(1, 2, 5, 2, 3, 1);      // Mirpur 1 - Agargaon
    roadadd(2, 3, 3, 3, 4, 2);      // Agargaon - Farmgate
    roadadd(2, 7, 4, 2, 3, 1);      // Agargaon - Mohakhali
    roadadd(3, 4, 2, 3, 4, 2);      // Farmgate - Karwan Bazar
    roadadd(3, 5, 3, 3, 4, 2);      // Farmgate - Shahbagh
    roadadd(4, 5, 2, 3, 4, 2);      // Karwan Bazar - Shahbagh
    roadadd(6, 7, 5, 2, 3, 1);      // Uttara - Mohakhali
    roadadd(7, 3, 4, 3, 4, 2);      // Mohakhali - Farmgate

    // notun road (extra location)
    roadadd(2, 13, 2, 2, 3, 1);     // Agargaon - Bijoy Sarani
    roadadd(13, 3, 2, 3, 3, 1);     // Bijoy Sarani - Farmgate
    roadadd(13, 7, 3, 2, 3, 1);     // Bijoy Sarani - Mohakhali
    roadadd(7, 10, 4, 2, 3, 1);     // Mohakhali - Gulshan 1
    roadadd(10, 11, 2, 2, 3, 1);    // Gulshan 1 - Banani
    roadadd(11, 7, 3, 2, 3, 1);     // Banani - Mohakhali
    roadadd(10, 15, 5, 2, 4, 1);    // Gulshan 1 - Rampura
    roadadd(15, 5, 5, 3, 4, 1);     // Rampura - Shahbagh
    roadadd(15, 9, 6, 3, 4, 1);     // Rampura - Motijheel
    roadadd(5, 8, 2, 3, 4, 2);      // Shahbagh - Paltan
    roadadd(8, 9, 2, 4, 4, 2);      // Paltan - Motijheel (Paltan area sobcheye jam)
    roadadd(4, 8, 3, 3, 4, 2);      // Karwan Bazar - Paltan
    roadadd(9, 14, 3, 2, 3, 1);     // Motijheel - Kamalapur
    roadadd(14, 5, 4, 3, 4, 1);     // Kamalapur - Shahbagh
    roadadd(12, 3, 3, 3, 4, 1);     // Dhanmondi - Farmgate
    roadadd(12, 5, 4, 3, 4, 2);     // Dhanmondi - Shahbagh
    roadadd(12, 1, 7, 3, 4, 1);     // Dhanmondi - Mirpur 1
    roadadd(4, 7, 3, 3, 4, 1);      // Karwan Bazar - Mohakhali

    // Metro Rail line (MRT-6 style), distance gulo approximate
    metroadd(6, 0, 8);      // Uttara - Mirpur 10
    metroadd(0, 2, 4);      // Mirpur 10 - Agargaon
    metroadd(2, 13, 2);     // Agargaon - Bijoy Sarani
    metroadd(13, 3, 2);     // Bijoy Sarani - Farmgate
    metroadd(3, 4, 2);      // Farmgate - Karwan Bazar
    metroadd(4, 5, 2);      // Karwan Bazar - Shahbagh
    metroadd(5, 8, 2);      // Shahbagh - Paltan
    metroadd(8, 9, 2);      // Paltan - Motijheel
}

void locations() {
    cout << "\nLocations:\n";

    for (int i = 0; i < N; i++) {
        cout << i + 1 << ". " << graph[i] << endl;
    }
}
// ================= [MEMBER 1] END =================
// ================= [MEMBER 2] START =====Real time + dijkstra Algorithm add in 2nd part============

// Dhaka time (UTC+6) ber kore, PC er timezone jai hok
void getTime(int &h, int &m) {
    if (manualTime) {
        h = manualHour;
        m = manualMin;
        return;
    }
    time_t t = time(0) + 6 * 3600;
    tm *g = gmtime(&t);
    h = g->tm_hour;
    m = g->tm_min;
}

int slotOf(int h) {
    if (h >= 5 && h < 12) return 0;    // Morning
    if (h >= 12 && h < 21) return 1;   // Evening
    return 2;                          // Night
}

bool metroRunning(int h) {
    return h >= METRO_START && h < METRO_END;
}

// useTraffic = false hole jam dhorbe na (sob road free), shudhu compare korar jonno
void dijk(int source, int hour, bool useTraffic) {
    int slot = slotOf(hour);

    for (int i = 0; i < N; i++) {
        d[i] = INF;
        dk[i] = 0;
        p[i] = -1;
        pm[i] = 0;
        done[i] = false;
    }

    d[source] = 0;  // if sourse to sourse than 0

    for (int step = 0; step < N; step++) {
        int u = -1;

        for (int i = 0; i < N; i++) {
            if (!done[i] && (u == -1 || d[i] < d[u])) {
                u = i;
            }
        }

        if (u == -1 || d[u] == INF) {
            break;
        }

        done[u] = true;

        for (int v = 0; v < N; v++) {
            int best = INF, mode = 0, km = 0;

            // road option
            if (r[u][v] > 0) {
                int jam = useTraffic ? jm[slot][u][v] : 1;
                best = r[u][v] * minPerKm[jam];
                km = r[u][v];
                mode = 0;
            }

            // metro option (shudhu metro cholar somoy)
            if (mt[u][v] > 0 && metroRunning(hour)) {
                int mc = mt[u][v] * METRO_MIN_PER_KM;
                if (mc < best) {
                    best = mc;
                    km = mt[u][v];
                    mode = 1;
                }
            }

            if (best != INF && d[u] + best < d[v]) {
                d[v] = d[u] + best;
                dk[v] = dk[u] + km;
                p[v] = u;
                pm[v] = mode;
            }
        }
    }
}

// path ta array te rakhe (start theke finish porjonto)
int getPath(int finish, int path[]) {
    int tmp[N], len = 0;
    for (int x = finish; x != -1; x = p[x]) {
        tmp[len++] = x;
    }
    for (int i = 0; i < len; i++) {
        path[i] = tmp[len - 1 - i];
    }
    return len;
}

void showtracking(int nextpoint) {
    if (p[nextpoint] != -1) {
        showtracking(p[nextpoint]);
        cout << " -> ";
    }

    cout << graph[nextpoint];
}

// protita leg er detail dekhay (road/metro, km, jam)
void showlegs(int finish, int hour) {
    int path[N];
    int len = getPath(finish, path);
    int slot = slotOf(hour);

    for (int i = 1; i < len; i++) {
        int a = path[i - 1], b = path[i];
        cout << "  " << graph[a] << " -> " << graph[b] << " : ";

        if (pm[b] == 1) {
            cout << "Metro, " << mt[a][b] << " km, "
                 << mt[a][b] * METRO_MIN_PER_KM << " min\n";
        }
        else {
            int jam = jm[slot][a][b];
            cout << "Road, " << r[a][b] << " km, "
                 << r[a][b] * minPerKm[jam] << " min, traffic: " << jamName[jam] << "\n";
        }
    }
}

void showTraffic(int hour, int minute) {
    int slot = slotOf(hour);
    cout << "\n--- Traffic status (" << slotName[slot] << ") at "
         << (hour < 10 ? "0" : "") << hour << ":" << (minute < 10 ? "0" : "") << minute << " ---\n";

    bool any = false;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (r[i][j] > 0 && jm[slot][i][j] >= 3) {
                cout << graph[i] << " <-> " << graph[j] << " : " << jamName[jm[slot][i][j]] << "\n";
                any = true;
            }
        }
    }
    if (!any) {
        cout << "No heavy jam right now.\n";
    }
    cout << "Metro: " << (metroRunning(hour) ? "Running" : "Not running now") << "\n";
}
// ================= [MEMBER 2] END =================
// ================= [MEMBER 3] START ========Main function theke algorithm call graph data call=========
int main() {
    setMapinfo(); // setmapinfo function call hoyeche

    int choice;  // user choice dicche.

    while (true) {
        int hour, minute;
        getTime(hour, minute);

        cout << "\n===== MAPX - DHAKA ROUTE =====\n";
        cout << "Time now: " << (hour < 10 ? "0" : "") << hour << ":" << (minute < 10 ? "0" : "") << minute
             << " (" << slotName[slotOf(hour)] << ")" << (manualTime ? " [manual]" : " [real time]") << "\n";
        cout << "1. Show locations\n";
        cout << "2. Find fastest route\n";   // console a home page hisebe show korbe
        cout << "3. Show current traffic\n";
        cout << "4. Set time manually / use real time\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            if (cin.eof()) { // end of file hole break korbe
                break;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Thank you for using MapX!\n";  // if user choifce 0
            break;
        }

        if (choice == 1) {  // if user choice 1 map ar all location show korbe
            locations();
        }
        else if (choice == 2) {  // user theke start ar finish input nibe
            int start, finish;

            locations();
            cout << "\nEnter starting location number: ";

            if (!(cin >> start)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
                continue;
            }

            cout << "Enter destination number: ";

            if (!(cin >> finish)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
                continue;
            }

            if (start < 1 || start > N || finish < 1 || finish > N) {
                cout << "Invalid location number.\n";
                continue;
            }

            start--;
            finish--;

            // 1st: jam charao (normal) route, compare korar jonno
            int normalPath[N], normalLen;
            dijk(start, hour, false);
            normalLen = getPath(finish, normalPath);

            // 2nd: real time jam soho route
            dijk(start, hour, true);
            int path[N];
            int len = getPath(finish, path);

            cout << "\n--- Your Fastest Route (" << slotName[slotOf(hour)] << ") ---\n";

            if (d[finish] == INF) {
                cout << "No route found.\n";
            }
            else {
                cout << "Route: ";
                showtracking(finish);
                cout << "\n";
                showlegs(finish, hour);
                cout << "Total distance: " << dk[finish] << " km\n"; // total distance output
                cout << "Estimated time: " << d[finish] << " min\n";

                // jam er karone route change hoyeche kina
                bool same = (len == normalLen);
                for (int i = 0; same && i < len; i++) {
                    if (path[i] != normalPath[i]) same = false;
                }
                if (!same) {
                    cout << "Note: Traffic er karone route change hoyeche.\n";
                }
            }
        }
        else if (choice == 3) {
            showTraffic(hour, minute);
        }
        else if (choice == 4) {
            int mode;
            cout << "1. Enter time manually\n2. Use real time\nChoose: ";
            if (!(cin >> mode)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
                continue;
            }

            if (mode == 2) {
                manualTime = false;
                cout << "Real time on.\n";
            }
            else if (mode == 1) {
                int h, m;
                cout << "Enter hour (0-23): ";
                if (!(cin >> h)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input.\n";
                    continue;
                }
                cout << "Enter minute (0-59): ";
                if (!(cin >> m)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input.\n";
                    continue;
                }
                if (h < 0 || h > 23 || m < 0 || m > 59) {
                    cout << "Invalid time.\n";
                    continue;
                }
                manualTime = true;
                manualHour = h;
                manualMin = m;
                cout << "Manual time set.\n";
            }
            else {
                cout << "Invalid choice.\n";
            }
        }
        else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
