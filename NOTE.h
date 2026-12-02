#ifndef NOTE_H
#define NOTE_H

#include <iosfwd>
#include <string>

class NOTE {
private:
    std::string surname_;
    std::string firstName_;
    std::string phone_;
    int birthday_[3]; // день, месяц, год

public:
    NOTE();
    NOTE(const std::string& surname, const std::string& firstName,
         const std::string& phone, int day, int month, int year);
    NOTE(const NOTE& other);
    NOTE& operator=(const NOTE& other);
    ~NOTE();

    const std::string& getSurname() const;
    const std::string& getFirstName() const;
    const std::string& getPhone() const;
    int getDay() const;
    int getMonth() const;
    int getYear() const;
    std::string getPhonePrefix() const;

    void setSurname(const std::string& surname);
    void setFirstName(const std::string& firstName);
    void setPhone(const std::string& phone);
    void setBirthday(int day, int month, int year);

    friend std::istream& operator>>(std::istream& in, NOTE& note);
    friend std::ostream& operator<<(std::ostream& out, const NOTE& note);
};

#endif
