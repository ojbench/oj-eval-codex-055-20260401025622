// Implementation for Problem 055 - ACM EXPRESS
#include <iostream>
#include <algorithm>
#include "base.hpp"

using namespace std;

struct date {
    int year, month, day;
    date() = default;
    date(int y, int m, int d) : year(y), month(m), day(d) {}
};

// Stream input for date: "<year> <month> <day>"
inline istream &operator>>(istream &is, date &dt) {
    return (is >> dt.year >> dt.month >> dt.day);
}

// Compare dates under simplified calendar: 360 days/year, 30 days/month
inline bool operator<(const date &a, const date &b) {
    long long ta = 1LL * a.year * 360 + 1LL * (a.month - 1) * 30 + (a.day - 1);
    long long tb = 1LL * b.year * 360 + 1LL * (b.month - 1) * 30 + (b.day - 1);
    return ta < tb;
}

class mail : public object {
protected:
    string postmark;
    date send_date;
    date arrive_date;

public:
    mail() = default;
    mail(string _contain_, string _postmark_, date send_d, date arrive_d)
        : object(_contain_), postmark(_postmark_), send_date(send_d), arrive_date(arrive_d) {}

    // Override virtuals
    string send_status(int /*y*/, int /*m*/, int /*d*/) override { return "not send"; }
    string type() override { return "no type"; }
    void print() override {
        object::print();
        cout << "[mail] postmark: " << postmark << endl;
    }

    void copy(object *o) override {
        contain = reinterpret_cast<mail *>(o)->contain;
        postmark = reinterpret_cast<mail *>(o)->postmark;
        send_date = reinterpret_cast<mail *>(o)->send_date;
        arrive_date = reinterpret_cast<mail *>(o)->arrive_date;
    }

    virtual ~mail() = default;
};

class air_mail : public mail {
protected:
    string airlines;
    date take_off_date;
    date land_date;

public:
    air_mail() = default;
    air_mail(string _contain_, string _postmark_, date send_d, date arrive_d,
             date take_off, date land, string _airline)
        : mail(_contain_, _postmark_, send_d, arrive_d), airlines(_airline),
          take_off_date(take_off), land_date(land) {}

    string send_status(int y, int m, int d) override {
        date ask_date(y, m, d);
        if (ask_date < send_date) return "mail not send";
        else if (ask_date < take_off_date) return "wait in airport";
        else if (ask_date < land_date) return "in flight";
        else if (ask_date < arrive_date) return "already land";
        else return "already arrive";
    }

    string type() override { return "air"; }

    void print() override {
        mail::print();
        cout << "[air] airlines: " << airlines << endl;
    }

    void copy(object *o) override {
        auto *p = reinterpret_cast<air_mail *>(o);
        contain = p->contain;
        postmark = p->postmark;
        send_date = p->send_date;
        arrive_date = p->arrive_date;
        airlines = p->airlines;
        take_off_date = p->take_off_date;
        land_date = p->land_date;
    }

    ~air_mail() override = default;
};

class train_mail : public mail {
protected:
    string *station_name = nullptr;
    date *station_time = nullptr;
    int len = 0;

public:
    train_mail() = default;
    train_mail(string _contain_, string _postmark_, date send_d, date arrive_d,
               string *sname, date *stime, int station_num)
        : mail(_contain_, _postmark_, send_d, arrive_d), len(station_num) {
        if (len > 0) {
            station_name = new string[len];
            station_time = new date[len];
            for (int i = 0; i < len; ++i) {
                station_name[i] = sname[i];
                station_time[i] = stime[i];
            }
        }
    }

    string send_status(int y, int m, int d) override {
        date ask(y, m, d);
        if (ask < send_date) return "mail not send";
        if (len == 0) {
            if (ask < arrive_date) return "in train";
            return "already arrive";
        }
        if (ask < station_time[0]) return "wait in station";
        for (int i = 0; i < len; ++i) {
            if (!(station_time[i] < ask) && !(ask < station_time[i])) {
                // ask == station_time[i]
                return string("stop at ") + station_name[i];
            }
            if (i + 1 < len) {
                if (station_time[i] < ask && ask < station_time[i + 1]) {
                    return string("in train");
                }
            }
        }
        if (station_time[len - 1] < ask && ask < arrive_date) return "in train";
        return "already arrive";
    }

    string type() override { return "train"; }

    void print() override {
        mail::print();
        cout << "[train] station_num: " << len << endl;
    }

    void copy(object *o) override {
        auto *p = reinterpret_cast<train_mail *>(o);
        // copy base
        contain = p->contain;
        postmark = p->postmark;
        send_date = p->send_date;
        arrive_date = p->arrive_date;
        // copy own
        // free existing
        if (station_name) delete[] station_name;
        if (station_time) delete[] station_time;
        len = p->len;
        station_name = nullptr; station_time = nullptr;
        if (len > 0) {
            station_name = new string[len];
            station_time = new date[len];
            for (int i = 0; i < len; ++i) {
                station_name[i] = p->station_name[i];
                station_time[i] = p->station_time[i];
            }
        }
    }

    ~train_mail() override {
        if (station_name) delete[] station_name;
        if (station_time) delete[] station_time;
        station_name = nullptr;
        station_time = nullptr;
        len = 0;
    }
};

class car_mail : public mail {
protected:
    int total_mile = 0;
    string driver;

public:
    car_mail() = default;
    car_mail(string _contain_, string _postmark_, date send_d, date arrive_d,
             int mile, string _driver)
        : mail(_contain_, _postmark_, send_d, arrive_d), total_mile(mile), driver(_driver) {}

    string send_status(int y, int m, int d) override {
        date ask(y, m, d);
        if (ask < send_date) return "mail not send";
        if (ask < arrive_date) {
            // elapsed/total * miles
            long long ask_days = 1LL * y * 360 + 1LL * (m - 1) * 30 + (d - 1);
            long long send_days = 1LL * send_date.year * 360 + 1LL * (send_date.month - 1) * 30 + (send_date.day - 1);
            long long arrive_days = 1LL * arrive_date.year * 360 + 1LL * (arrive_date.month - 1) * 30 + (arrive_date.day - 1);
            long long elapsed = ask_days - send_days;
            long long total = max(1LL, arrive_days - send_days);
            double current_mile = (double)elapsed / (double)total * (double)total_mile;
            return to_string(current_mile);
        }
        return "already arrive";
    }

    string type() override { return "car"; }

    void print() override {
        mail::print();
        cout << "[car] driver_name: " << driver << endl;
    }

    void copy(object *o) override {
        auto *p = reinterpret_cast<car_mail *>(o);
        contain = p->contain;
        postmark = p->postmark;
        send_date = p->send_date;
        arrive_date = p->arrive_date;
        total_mile = p->total_mile;
        driver = p->driver;
    }

    ~car_mail() override = default;
};

void obj_swap(object *&lhs, object *&rhs) {
    object *tmp = lhs;
    lhs = rhs;
    rhs = tmp;
}

