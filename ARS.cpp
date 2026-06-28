

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <sstream>

using namespace std;

// ─────────────────────────────────────────
//  UTILITY: Generate unique ID
// ─────────────────────────────────────────
string generateID(string prefix) {
    srand((unsigned)time(0));
    return prefix + to_string(1000 + rand() % 9000);
}

string currentDateTime() {
    time_t now = time(0);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", localtime(&now));
    return string(buf);
}

void printLine(char c = '=', int len = 54) {
    for (int i = 0; i < len; i++) cout << c;
    cout << "\n";
}

void printHeader(string title) {
    cout << "\n";
    printLine();
    cout << "  " << title << "\n";
    printLine();
}


// ─────────────────────────────────────────
//  CLASS 1: Seat
// ─────────────────────────────────────────
class Seat {
private:
    string seatNumber;   // e.g. "1A", "12C"
    string seatClass;    // Economy / Business / First
    bool   isBooked;
    float  price;

public:
    Seat() : seatNumber(""), seatClass("Economy"), isBooked(false), price(0) {}

    Seat(string num, string cls, float p)
        : seatNumber(num), seatClass(cls), isBooked(false), price(p) {}

    // Setters
    void setSeatNumber(string n) { seatNumber = n;  }
    void setSeatClass(string c)  { seatClass  = c;  }
    void setBooked(bool b)       { isBooked   = b;  }
    void setPrice(float p)       { price      = p;  }

    // Getters
    string getSeatNumber() const { return seatNumber; }
    string getSeatClass()  const { return seatClass;  }
    bool   getBooked()     const { return isBooked;   }
    float  getPrice()      const { return price;      }

    void display() const {
        cout << "  [" << setw(3) << left << seatNumber << "] "
             << setw(10) << seatClass
             << "  Rs." << setw(8) << fixed << setprecision(0) << price
             << "  " << (isBooked ? "❌ Booked" : "✔ Available") << "\n";
    }
};


// ─────────────────────────────────────────
//  CLASS 2: Flight
// ─────────────────────────────────────────
class Flight {
private:
    string flightNumber;
    string origin;
    string destination;
    string departureDate;
    string departureTime;
    string arrivalTime;
    string airline;
    int    totalSeats;
    vector<Seat> seats;

    void initSeats() {
        seats.clear();
        // First Class: rows 1-2, seats A-D
        string firstRows[] = {"1","2"};
        for (auto& r : firstRows)
            for (char c = 'A'; c <= 'D'; c++)
                seats.push_back(Seat(r + c, "First",    25000.0f));

        // Business: rows 3-6
        string bizRows[] = {"3","4","5","6"};
        for (auto& r : bizRows)
            for (char c = 'A'; c <= 'F'; c++)
                seats.push_back(Seat(r + c, "Business", 15000.0f));

        // Economy: rows 7-20
        for (int r = 7; r <= 20; r++)
            for (char c = 'A'; c <= 'F'; c++)
                seats.push_back(Seat(to_string(r) + c, "Economy", 8000.0f));

        totalSeats = (int)seats.size();
    }

public:
    Flight() : flightNumber(""), origin(""), destination(""),
               departureDate(""), departureTime(""), arrivalTime(""),
               airline(""), totalSeats(0) {}

    Flight(string fn, string orig, string dest,
           string date, string dep, string arr, string al)
        : flightNumber(fn), origin(orig), destination(dest),
          departureDate(date), departureTime(dep), arrivalTime(arr),
          airline(al) {
        initSeats();
    }

    // Setters
    void setFlightNumber(string f)   { flightNumber   = f; }
    void setOrigin(string o)         { origin         = o; }
    void setDestination(string d)    { destination    = d; }
    void setDepartureDate(string d)  { departureDate  = d; }
    void setDepartureTime(string t)  { departureTime  = t; }
    void setArrivalTime(string t)    { arrivalTime    = t; }
    void setAirline(string a)        { airline        = a; }

    // Getters
    string getFlightNumber()  const { return flightNumber;  }
    string getOrigin()        const { return origin;        }
    string getDestination()   const { return destination;   }
    string getDepartureDate() const { return departureDate; }
    string getDepartureTime() const { return departureTime; }
    string getArrivalTime()   const { return arrivalTime;   }
    string getAirline()       const { return airline;       }
    int    getTotalSeats()    const { return totalSeats;    }

    int getAvailableSeats() const {
        int cnt = 0;
        for (auto& s : seats) if (!s.getBooked()) cnt++;
        return cnt;
    }

    vector<Seat>& getSeats() { return seats; }

    Seat* findSeat(string seatNum) {
        for (auto& s : seats)
            if (s.getSeatNumber() == seatNum) return &s;
        return nullptr;
    }

    void displayFlightInfo() const {
        cout << "  ┌────────────────────────────────────────────────┐\n";
        cout << "  │ Flight   : " << left << setw(38) << flightNumber      << "│\n";
        cout << "  │ Airline  : " << left << setw(38) << airline           << "│\n";
        cout << "  │ Route    : " << left << setw(38) << (origin + " → " + destination) << "│\n";
        cout << "  │ Date     : " << left << setw(38) << departureDate     << "│\n";
        cout << "  │ Departs  : " << left << setw(38) << departureTime     << "│\n";
        cout << "  │ Arrives  : " << left << setw(38) << arrivalTime       << "│\n";
        cout << "  │ Seats    : " << left << setw(38) << (to_string(getAvailableSeats()) + " available / " + to_string(totalSeats) + " total") << "│\n";
        cout << "  └────────────────────────────────────────────────┘\n";
    }

    void displaySeatMap() {
        cout << "\n  ── SEAT MAP ──\n";
        cout << "  Class       Seats Available\n";
        printLine('-', 54);
        cout << "  FIRST CLASS (Rows 1-2)\n";
        for (auto& s : seats)
            if (s.getSeatClass() == "First") s.display();
        cout << "\n  BUSINESS CLASS (Rows 3-6)\n";
        for (auto& s : seats)
            if (s.getSeatClass() == "Business") s.display();
        cout << "\n  ECONOMY CLASS (Rows 7-20)\n";
        for (auto& s : seats)
            if (s.getSeatClass() == "Economy") s.display();
    }
};


// ─────────────────────────────────────────
//  CLASS 3: Passenger
// ─────────────────────────────────────────
class Passenger {
protected:
    string passengerID;
    string name;
    string cnic;
    string phone;
    string email;
    int    age;

public:
    Passenger() : passengerID(""), name(""), cnic(""), phone(""), email(""), age(0) {}

    Passenger(string id, string n, string c, string ph, string em, int a)
        : passengerID(id), name(n), cnic(c), phone(ph), email(em), age(a) {}

    // Setters
    void setPassengerID(string id) { passengerID = id; }
    void setName(string n)         { name   = n;  }
    void setCnic(string c)         { cnic   = c;  }
    void setPhone(string ph)       { phone  = ph; }
    void setEmail(string em)       { email  = em; }
    void setAge(int a)             { age    = a;  }

    // Getters
    string getPassengerID() const { return passengerID; }
    string getName()        const { return name;  }
    string getCnic()        const { return cnic;  }
    string getPhone()       const { return phone; }
    string getEmail()       const { return email; }
    int    getAge()         const { return age;   }

    virtual void displayInfo() const {
        cout << "  Passenger ID : " << passengerID << "\n";
        cout << "  Name         : " << name        << "\n";
        cout << "  CNIC         : " << cnic        << "\n";
        cout << "  Phone        : " << phone       << "\n";
        cout << "  Email        : " << email       << "\n";
        cout << "  Age          : " << age         << "\n";
    }

    virtual ~Passenger() {}
};


// ─────────────────────────────────────────
//  CLASS 4: FrequentFlyer (Inherits Passenger)
// ─────────────────────────────────────────
class FrequentFlyer : public Passenger {
private:
    string membershipID;
    int    miles;
    string tier;   // Silver / Gold / Platinum

public:
    FrequentFlyer() : Passenger(), membershipID(""), miles(0), tier("Silver") {}

    FrequentFlyer(string id, string n, string c, string ph, string em, int a,
                  string mid, int m, string t)
        : Passenger(id, n, c, ph, em, a), membershipID(mid), miles(m), tier(t) {}

    void addMiles(int m)              { miles += m; }
    string getMembershipID()    const { return membershipID; }
    int    getMiles()           const { return miles;        }
    string getTier()            const { return tier;         }

    // Discount: Silver=5%, Gold=10%, Platinum=15%
    float getDiscount() const {
        if (tier == "Platinum") return 0.15f;
        if (tier == "Gold")     return 0.10f;
        return 0.05f;
    }

    void displayInfo() const override {
        Passenger::displayInfo();
        cout << "  Membership   : " << membershipID << " [" << tier << "]\n";
        cout << "  Miles        : " << miles        << "\n";
        cout << "  Discount     : " << (int)(getDiscount()*100) << "%\n";
    }
};


// ─────────────────────────────────────────
//  CLASS 5: Payment
// ─────────────────────────────────────────
class Payment {
private:
    string paymentID;
    string method;      // Cash / Card / EasyPaisa / JazzCash
    float  amount;
    float  discount;
    float  finalAmount;
    bool   isPaid;
    string paymentDate;

public:
    Payment() : paymentID(""), method(""), amount(0), discount(0),
                finalAmount(0), isPaid(false), paymentDate("") {}

    Payment(string id, string m, float amt, float disc)
        : paymentID(id), method(m), amount(amt), discount(disc), isPaid(false) {
        finalAmount = amt - (amt * disc);
        paymentDate = currentDateTime();
    }

    void processPayment() { isPaid = true; paymentDate = currentDateTime(); }

    // Getters
    string getPaymentID()   const { return paymentID;   }
    string getMethod()      const { return method;      }
    float  getAmount()      const { return amount;      }
    float  getDiscount()    const { return discount;    }
    float  getFinalAmount() const { return finalAmount; }
    bool   getIsPaid()      const { return isPaid;      }
    string getPaymentDate() const { return paymentDate; }

    void displayReceipt() const {
        cout << "  Payment ID   : " << paymentID                    << "\n";
        cout << "  Method       : " << method                       << "\n";
        cout << "  Base Fare    : Rs. " << fixed << setprecision(2) << amount      << "\n";
        cout << "  Discount     : " << (int)(discount*100) << "%  (-Rs. "
             << fixed << setprecision(2) << amount*discount         << ")\n";
        cout << "  Total Paid   : Rs. " << fixed << setprecision(2) << finalAmount << "\n";
        cout << "  Status       : " << (isPaid ? "✔ PAID" : "✘ PENDING")           << "\n";
        cout << "  Date         : " << paymentDate                  << "\n";
    }
};


// ─────────────────────────────────────────
//  CLASS 6: Booking (Ticket)
// ─────────────────────────────────────────
class Booking {
private:
    string    bookingID;
    string    passengerID;
    string    passengerName;
    string    flightNumber;
    string    origin;
    string    destination;
    string    departureDate;
    string    seatNumber;
    string    seatClass;
    float     ticketPrice;
    string    bookingDate;
    string    status;    // CONFIRMED / CANCELLED
    Payment   payment;

public:
    Booking() : bookingID(""), passengerID(""), passengerName(""),
                flightNumber(""), origin(""), destination(""),
                departureDate(""), seatNumber(""), seatClass(""),
                ticketPrice(0), bookingDate(""), status("CONFIRMED") {}

    Booking(string bid, string pid, string pname,
            string fn, string orig, string dest, string date,
            string seat, string cls, float price, Payment pay)
        : bookingID(bid), passengerID(pid), passengerName(pname),
          flightNumber(fn), origin(orig), destination(dest),
          departureDate(date), seatNumber(seat), seatClass(cls),
          ticketPrice(price), bookingDate(currentDateTime()),
          status("CONFIRMED"), payment(pay) {}

    // Setters
    void setStatus(string s) { status = s; }

    // Getters
    string  getBookingID()     const { return bookingID;     }
    string  getPassengerID()   const { return passengerID;   }
    string  getPassengerName() const { return passengerName; }
    string  getFlightNumber()  const { return flightNumber;  }
    string  getSeatNumber()    const { return seatNumber;    }
    string  getStatus()        const { return status;        }
    float   getTicketPrice()   const { return ticketPrice;   }
    Payment getPayment()       const { return payment;       }

    void printTicket() const {
        cout << "\n";
        printLine('*');
        cout << "  ✈  BOARDING PASS / E-TICKET\n";
        printLine('*');
        cout << "  Booking ID   : " << bookingID                   << "\n";
        cout << "  Passenger    : " << passengerName               << "\n";
        cout << "  Passenger ID : " << passengerID                 << "\n";
        printLine('-');
        cout << "  Flight       : " << flightNumber                << "\n";
        cout << "  Route        : " << origin << " → " << destination << "\n";
        cout << "  Date         : " << departureDate               << "\n";
        cout << "  Seat         : " << seatNumber                  << "  [" << seatClass << "]\n";
        printLine('-');
        payment.displayReceipt();
        printLine('-');
        cout << "  Booked On    : " << bookingDate                 << "\n";
        cout << "  Status       : " << status                      << "\n";
        printLine('*');
        cout << "  Thank you for flying with us!\n";
        printLine('*');
    }

    // Save booking to file (one line per booking)
    string toFileLine() const {
        ostringstream oss;
        oss << bookingID     << "|" << passengerID  << "|" << passengerName << "|"
            << flightNumber  << "|" << origin       << "|" << destination   << "|"
            << departureDate << "|" << seatNumber   << "|" << seatClass     << "|"
            << ticketPrice   << "|" << bookingDate  << "|" << status        << "|"
            << payment.getMethod() << "|" << payment.getFinalAmount();
        return oss.str();
    }
};


// ─────────────────────────────────────────
//  CLASS 7: AirlineSystem (Main Controller)
// ─────────────────────────────────────────
class AirlineSystem {
private:
    vector<Flight>    flights;
    vector<Passenger*> passengers;
    vector<Booking>   bookings;

    string bookingFile   = "bookings.txt";
    string passengerFile = "passengers.txt";

    // ── Seed sample flights
    void initFlights() {
        flights.push_back(Flight("PK-301", "Karachi",   "Lahore",   "2026-07-15", "08:00", "10:00", "PIA"));
        flights.push_back(Flight("PK-502", "Lahore",    "Islamabad","2026-07-16", "11:30", "12:30", "PIA"));
        flights.push_back(Flight("ER-101", "Karachi",   "Dubai",    "2026-07-17", "14:00", "17:00", "Emirates"));
        flights.push_back(Flight("PA-205", "Islamabad", "London",   "2026-07-18", "22:00", "05:00", "Pakistan Air"));
        flights.push_back(Flight("FY-303", "Lahore",    "Karachi",  "2026-07-19", "07:45", "09:45", "FlyJinnah"));
    }

    void saveBookingsToFile() {
        ofstream f(bookingFile);
        for (auto& b : bookings)
            f << b.toFileLine() << "\n";
        f.close();
    }

    Flight* findFlight(string fn) {
        for (auto& f : flights)
            if (f.getFlightNumber() == fn) return &f;
        return nullptr;
    }

    Booking* findBooking(string bid) {
        for (auto& b : bookings)
            if (b.getBookingID() == bid) return &b;
        return nullptr;
    }

public:
    AirlineSystem() { initFlights(); }

    ~AirlineSystem() {
        for (auto p : passengers) delete p;
    }

    // ── 1. DISPLAY ALL FLIGHTS
    void displayFlights() {
        printHeader("  AVAILABLE FLIGHTS");
        if (flights.empty()) { cout << "  No flights available.\n"; return; }
        for (auto& f : flights) {
            f.displayFlightInfo();
            cout << "\n";
        }
    }

    // ── 2. SEARCH FLIGHTS
    void searchFlights() {
        cin.ignore();
        string from, to;
        printHeader("  SEARCH FLIGHTS");
        cout << "  From (City) : "; getline(cin, from);
        cout << "  To   (City) : "; getline(cin, to);

        // case-insensitive
        transform(from.begin(), from.end(), from.begin(), ::tolower);
        transform(to.begin(),   to.end(),   to.begin(),   ::tolower);

        bool found = false;
        for (auto& f : flights) {
            string o = f.getOrigin(),      d = f.getDestination();
            transform(o.begin(), o.end(), o.begin(), ::tolower);
            transform(d.begin(), d.end(), d.begin(), ::tolower);
            if (o.find(from) != string::npos && d.find(to) != string::npos) {
                f.displayFlightInfo();
                found = true;
            }
        }
        if (!found) cout << "  No flights found for that route.\n";
    }

    // ── 3. BOOK FLIGHT (Full flow)
    void bookFlight() {
        printHeader("  BOOK A FLIGHT");

        // Step 1: pick flight
        cout << "  Available Flights:\n\n";
        for (auto& f : flights) f.displayFlightInfo();

        string fn;
        cout << "\n  Enter Flight Number: "; cin >> fn;
        Flight* flight = findFlight(fn);
        if (!flight) { cout << "  ✘ Flight not found.\n"; return; }
        if (flight->getAvailableSeats() == 0) { cout << "  ✘ No seats available.\n"; return; }

        // Step 2: show seat map
        flight->displaySeatMap();

        string seatNum;
        cout << "\n  Enter Seat Number (e.g. 7A, 3B): "; cin >> seatNum;
        transform(seatNum.begin(), seatNum.end(), seatNum.begin(), ::toupper);

        Seat* seat = flight->findSeat(seatNum);
        if (!seat)               { cout << "  ✘ Seat not found.\n";   return; }
        if (seat->getBooked())   { cout << "  ✘ Seat already taken.\n"; return; }

        // Step 3: passenger details
        printHeader("  PASSENGER DETAILS");
        string name, cnic, phone, email; int age;
        cin.ignore();
        cout << "  Full Name  : "; getline(cin, name);
        cout << "  CNIC       : "; getline(cin, cnic);
        cout << "  Phone      : "; getline(cin, phone);
        cout << "  Email      : "; getline(cin, email);
        cout << "  Age        : "; cin >> age;

        // Step 4: Frequent Flyer?
        float discount = 0.0f;
        char ff;
        cout << "\n  Are you a Frequent Flyer member? (y/n): "; cin >> ff;
        if (ff == 'y' || ff == 'Y') {
            string mid, tier;
            cout << "  Membership ID : "; cin >> mid;
            cout << "  Tier (Silver/Gold/Platinum): "; cin >> tier;
            FrequentFlyer* ffp = new FrequentFlyer(
                generateID("P"), name, cnic, phone, email, age, mid, 0, tier);
            discount = ffp->getDiscount();
            cout << "  ✔ Frequent Flyer discount: " << (int)(discount*100) << "%\n";
            passengers.push_back(ffp);
        } else {
            Passenger* p = new Passenger(generateID("P"), name, cnic, phone, email, age);
            passengers.push_back(p);
        }

        string passengerID = passengers.back()->getPassengerID();

        // Step 5: Payment
        printHeader("  PAYMENT");
        float basePrice = seat->getPrice();
        float finalPrice = basePrice - (basePrice * discount);
        cout << "  Base Fare    : Rs. " << fixed << setprecision(2) << basePrice  << "\n";
        if (discount > 0)
            cout << "  Discount     : " << (int)(discount*100) << "% off\n";
        cout << "  Total Payable: Rs. " << fixed << setprecision(2) << finalPrice << "\n\n";

        cout << "  Select Payment Method:\n";
        cout << "   1. Cash\n   2. Credit/Debit Card\n   3. EasyPaisa\n   4. JazzCash\n";
        cout << "  Choice: ";
        int pm; cin >> pm;
        string methods[] = {"Cash","Credit/Debit Card","EasyPaisa","JazzCash"};
        string method = (pm >= 1 && pm <= 4) ? methods[pm-1] : "Cash";

        if (pm == 2) {
            string cardNum, expiry, cvv;
            cin.ignore();
            cout << "  Card Number (16 digits): "; getline(cin, cardNum);
            cout << "  Expiry (MM/YY)         : "; getline(cin, expiry);
            cout << "  CVV                    : "; getline(cin, cvv);
            cout << "  ✔ Card verified!\n";
        } else if (pm == 3 || pm == 4) {
            string mobileNum;
            cout << "  Mobile Number: "; cin >> mobileNum;
            cout << "  ✔ OTP sent. Simulating payment...\n";
        }

        Payment payment(generateID("PAY"), method, basePrice, discount);
        payment.processPayment();

        // Step 6: Confirm booking
        string bookingID = generateID("BK");
        seat->setBooked(true);

        Booking booking(bookingID, passengerID, name,
                        fn, flight->getOrigin(), flight->getDestination(),
                        flight->getDepartureDate(), seatNum,
                        seat->getSeatClass(), finalPrice, payment);

        bookings.push_back(booking);
        saveBookingsToFile();

        // Print ticket
        booking.printTicket();
        cout << "\n  ✔ Booking confirmed! Keep your Booking ID: " << bookingID << "\n";
    }

    // ── 4. VIEW TICKET
    void viewTicket() {
        string bid;
        printHeader("  VIEW TICKET");
        cout << "  Enter Booking ID: "; cin >> bid;
        Booking* b = findBooking(bid);
        if (!b) { cout << "  ✘ Booking not found.\n"; return; }
        b->printTicket();
    }

    // ── 5. CANCEL BOOKING
    void cancelBooking() {
        string bid;
        printHeader("  CANCEL BOOKING");
        cout << "  Enter Booking ID: "; cin >> bid;
        Booking* b = findBooking(bid);
        if (!b)  { cout << "  ✘ Booking not found.\n"; return; }
        if (b->getStatus() == "CANCELLED") { cout << "  ✘ Already cancelled.\n"; return; }

        char confirm;
        cout << "  Passenger : " << b->getPassengerName() << "\n";
        cout << "  Flight    : " << b->getFlightNumber()  << "\n";
        cout << "  Seat      : " << b->getSeatNumber()    << "\n";
        cout << "  Fare Paid : Rs. " << fixed << setprecision(2) << b->getTicketPrice() << "\n\n";
        cout << "  Confirm cancellation? (y/n): "; cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            b->setStatus("CANCELLED");

            // Free the seat back on the flight
            Flight* f = findFlight(b->getFlightNumber());
            if (f) {
                Seat* s = f->findSeat(b->getSeatNumber());
                if (s) s->setBooked(false);
            }

            // Refund: 80% refund (20% cancellation fee)
            float refund = b->getTicketPrice() * 0.80f;
            saveBookingsToFile();
            cout << "\n  ✔ Booking cancelled.\n";
            cout << "  Refund Amount : Rs. " << fixed << setprecision(2) << refund
                 << "  (80% refund, 20% cancellation fee)\n";
        } else {
            cout << "  Cancellation aborted.\n";
        }
    }

    // ── 6. VIEW ALL BOOKINGS
    void viewAllBookings() {
        printHeader("  ALL BOOKINGS");
        if (bookings.empty()) { cout << "  No bookings yet.\n"; return; }
        for (auto& b : bookings) {
            cout << "  Booking ID: " << b.getBookingID()
                 << "  | Flight: " << b.getFlightNumber()
                 << "  | Passenger: " << b.getPassengerName()
                 << "  | Seat: " << b.getSeatNumber()
                 << "  | Status: " << b.getStatus() << "\n";
        }
    }

    // ── 7. VIEW PASSENGER RECORDS
    void viewPassengerRecords() {
        printHeader("  PASSENGER RECORDS");
        if (passengers.empty()) { cout << "  No passengers registered.\n"; return; }
        for (auto* p : passengers) {
            p->displayInfo();
            printLine('-', 44);
        }
    }
};


// ─────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────
void printMainMenu() {
    cout << "\n";
    printLine('=', 54);
    cout << "     ✈  AIRLINE RESERVATION SYSTEM\n";
    printLine('=', 54);
    cout << "   1.  View All Flights\n";
    cout << "   2.  Search Flights\n";
    cout << "   3.  Book a Flight\n";
    cout << "   4.  View Ticket / Boarding Pass\n";
    cout << "   5.  Cancel Booking\n";
    cout << "   6.  View All Bookings\n";
    cout << "   7.  View Passenger Records\n";
    cout << "   0.  Exit\n";
    printLine('=', 54);
    cout << "   Enter choice: ";
}


// ─────────────────────────────────────────
//  MAIN — Objects Created Here
// ─────────────────────────────────────────
int main() {

    // ── Object: Seat
    Seat seat1("5A", "Business", 15000.0f);
    Seat seat2("12C", "Economy", 8000.0f);

    // ── Object: Flight
    Flight flight1("PK-999", "Karachi", "Dubai", "2026-08-01", "09:00", "12:00", "PIA");

    // ── Object: Passenger
    Passenger passenger1("P001", "Ahmed Ali", "42101-1234567-1",
                         "03001234567", "ahmed@email.com", 28);

    // ── Object: FrequentFlyer (inherits Passenger)
    FrequentFlyer ffPassenger("P002", "Sara Khan", "35202-9876543-2",
                               "03111234567", "sara@email.com", 32,
                               "FF-5521", 12000, "Gold");

    // ── Object: Payment
    Payment payment1("PAY001", "Credit Card", 15000.0f, 0.10f);
    payment1.processPayment();

    // ── Display demo objects
    cout << "\n";
    printLine('*', 54);
    cout << "   DEMO: Pre-built Objects\n";
    printLine('*', 54);

    cout << "\n  >> Flight Object:\n";
    flight1.displayFlightInfo();

    cout << "\n  >> Seat Object 1:\n"; seat1.display();
    cout << "  >> Seat Object 2:\n";  seat2.display();

    cout << "\n  >> Passenger Object:\n";
    passenger1.displayInfo();

    cout << "\n  >> FrequentFlyer Object (inherits Passenger):\n";
    ffPassenger.displayInfo();

    cout << "\n  >> Payment Object:\n";
    payment1.displayReceipt();

    // ── Main system object
    AirlineSystem airline;   // <-- Main object

    int choice;
    do {
        printMainMenu();
        cin >> choice;
        switch (choice) {
            case 1: airline.displayFlights();       break;
            case 2: airline.searchFlights();        break;
            case 3: airline.bookFlight();           break;
            case 4: airline.viewTicket();           break;
            case 5: airline.cancelBooking();        break;
            case 6: airline.viewAllBookings();      break;
            case 7: airline.viewPassengerRecords(); break;
            case 0: cout << "\n  Thank you! Safe travels! ✈\n\n"; break;
            default: cout << "  Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}