#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// win = 3 points
const int WIN_PTS = 3;
const int MAXT = 8;

// reads a number. if the user types letters instead, it
// clears the error and asks again instead of hanging.
int readNum(string msg)
{
    int v;
    while (true)
    {
        cout << msg;
        if (cin >> v) return v;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  !! that's not a number, try again" << endl;
    }
}

int main()
{
    string tname[MAXT];
    int p[MAXT], w[MAXT], d[MAXT], l[MAXT];
    int gf[MAXT], ga[MAXT], pts[MAXT];

    int n;

    cout << "===== LEAGUE MANAGER =====" << endl;
    cout << "Enter the teams, then record the match results." << endl;
    cout << "The program builds the table and shows the top scorer." << endl << endl;

    // number of teams
    do
    {
        n = readNum("How many teams? (2 to 8): ");
        if (n < 2 || n > MAXT)
            cout << "  !! that's not a valid number, try again" << endl;
    } while (n < 2 || n > MAXT);

    // read the names
    cout << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "Team " << i + 1 << " name: ";
        cin >> tname[i];
        p[i] = 0; w[i] = 0; d[i] = 0; l[i] = 0;
        gf[i] = 0; ga[i] = 0; pts[i] = 0;
    }

    int choice;

    do
    {
        cout << endl;
        cout << "--- MENU ---" << endl;
        cout << "1) record a match" << endl;
        cout << "2) show the table" << endl;
        cout << "3) top scorer" << endl;
        cout << "4) statistics" << endl;
        cout << "5) exit" << endl;
        choice = readNum("your choice: ");

        switch (choice)
        {
        case 1:
        {
            int h, a, hg, ag;

            cout << endl << "teams:" << endl;
            for (int i = 0; i < n; i++)
                cout << "  " << i + 1 << ") " << tname[i] << endl;

            h = readNum("home team number: ");
            a = readNum("away team number: ");

            // both numbers have to be real teams
            if (h < 1 || h > n || a < 1 || a > n)
            {
                cout << "  !! there is no team with that number" << endl;
                break;
            }
            if (h == a)
            {
                cout << "  !! a team can't play itself" << endl;
                break;
            }

            hg = readNum("goals for " + tname[h - 1] + ": ");
            ag = readNum("goals for " + tname[a - 1] + ": ");

            if (hg < 0 || ag < 0)
            {
                cout << "  !! goals can't be negative, result not recorded" << endl;
                break;
            }

            h = h - 1;
            a = a - 1;

            p[h]++; p[a]++;
            gf[h] += hg;  ga[h] += ag;
            gf[a] += ag;  ga[a] += hg;

            if (hg > ag)
            {
                w[h]++; l[a]++;
                pts[h] = pts[h] + WIN_PTS;
            }
            else if (ag > hg)
            {
                w[a]++; l[h]++;
                pts[a] = pts[a] + WIN_PTS;
            }
            else
            {
                d[h]++; d[a]++;
                pts[h]++; pts[a]++;
            }

            cout << endl << "  saved: " << tname[h] << " " << hg << " - " << ag
                 << " " << tname[a] << endl;
            break;
        }
        case 2:
        {
            // check if anything was played at all
            bool played = false;
            for (int i = 0; i < n; i++)
                if (p[i] > 0) played = true;

            if (!played)
            {
                cout << endl << "  no matches recorded yet" << endl;
                break;
            }

            // order[] holds team numbers, sorted by points then goal diff
            int order[MAXT];
            for (int i = 0; i < n; i++) order[i] = i;

            for (int pass = 0; pass < n - 1; pass++)
            {
                for (int i = 0; i < n - 1 - pass; i++)
                {
                    int x = order[i], y = order[i + 1];
                    int gdx = gf[x] - ga[x];
                    int gdy = gf[y] - ga[y];
                    bool swap = false;

                    if (pts[y] > pts[x])
                        swap = true;
                    else if (pts[y] == pts[x])
                    {
                        // same points, so goal difference decides
                        if (gdy > gdx)
                            swap = true;
                        else if (gdy == gdx)
                        {
                            // still equal, more goals scored wins
                            if (gf[y] > gf[x]) swap = true;
                        }
                    }

                    if (swap)
                    {
                        int tmp = order[i];
                        order[i] = order[i + 1];
                        order[i + 1] = tmp;
                    }
                }
            }

            cout << endl;
            cout << "---------------------------------------------" << endl;
            cout << left << setw(4) << "#" << setw(14) << "team" << setw(4) << "P"
                 << setw(4) << "W" << setw(4) << "D" << setw(4) << "L"
                 << setw(5) << "GF" << setw(5) << "GA" << setw(5) << "GD"
                 << setw(5) << "Pts" << endl;
            cout << "---------------------------------------------" << endl;

            for (int k = 0; k < n; k++)
            {
                int t = order[k];
                int gd = gf[t] - ga[t];
                cout << left << setw(4) << k + 1 << setw(14) << tname[t] << setw(4) << p[t]
                     << setw(4) << w[t] << setw(4) << d[t] << setw(4) << l[t]
                     << setw(5) << gf[t] << setw(5) << ga[t] << setw(5) << gd
                     << setw(5) << pts[t] << endl;
            }
            cout << "---------------------------------------------" << endl;
            cout << "leader: " << tname[order[0]] << " with " << pts[order[0]] << " points" << endl;
            break;
        }
        case 3:
        {
            int best = 0;
            for (int i = 1; i < n; i++)
                if (gf[i] > gf[best]) best = i;

            if (gf[best] == 0)
                cout << endl << "  nobody scored yet" << endl;
            else
            {
                cout << endl << "  top scorer: " << tname[best] << " with " << gf[best] << " goals" << endl;
                // strong attack check
                if (gf[best] >= 10 && p[best] > 0)
                    cout << "  that's a strong attack" << endl;
            }
            break;
        }
        case 4:
        {
            int totalGoals = 0, totalPlayed = 0;
            for (int i = 0; i < n; i++)
            {
                totalGoals += gf[i];
                totalPlayed += p[i];
            }
            int matches = totalPlayed / 2;

            cout << endl;
            cout << "  matches played : " << matches << endl;
            cout << "  goals scored   : " << totalGoals << endl;

            if (matches > 0)
            {
                double avg = (double) totalGoals / matches;
                cout << fixed << setprecision(2);
                cout << "  goals per match: " << avg << endl;
            }
            else
                cout << "  goals per match: no matches yet" << endl;
            break;
        }
        case 5:
            cout << endl << "bye" << endl;
            break;
        default:
            cout << endl << "  !! wrong choice, pick 1 to 5" << endl;
        }

    } while (choice != 5);

    return 0;
}
