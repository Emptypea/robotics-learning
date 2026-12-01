#include <iostream>

class Motor{
    private:

        const char* name_;
        double limit_;

    public:

        Motor(const char* name, double limit)
            : name_(name), limit_(limit){}

        virtual ~Motor(){}

        double command(double cmd){
            if(cmd > limit_){
                cmd = limit_;
            } else if (cmd < -limit_){
                cmd = -limit_;
            }
            apply(cmd);
            return cmd;
        }

        const char* name() const {
            return name_;
        }

        virtual double speed() const = 0;   // get current speed of the motor

    protected:

        virtual void apply(double cmd) = 0; // apply the command to the motor (hardware or simulation)

};

class SimMotor: public Motor {
    private:

        double speed_ = 0.0;

    public:

        SimMotor(const char* name, double limit) :
            Motor(name, limit){}

        double speed() const override{
            return speed_;
        }

    protected:

        void apply(double cmd) override{
            speed_ = cmd;
        }

};

class ReversedMotor : public Motor {
    private:

        double speed_ = 0.0;

    public:

        ReversedMotor(const char* name, double limit) :
            Motor(name, limit){}

        double speed() const override{
            return speed_;
        }

    protected:

        void apply(double cmd) override{
            speed_ = -cmd;
        }
};



int main(){

    struct Case {
        const char *label;
        bool reversed;
        double limit;
        double cmd;
        double want_ret;
        double want_speed;
    };

    static const Case cases[] = {
        {"sim_within",       false, 1.0,  0.5,   0.5,   0.5},
        {"sim_above",        false, 1.0,  3.0,   1.0,   1.0},
        {"sim_below",        false, 1.0, -3.0,  -1.0,  -1.0},
        {"sim_at_neg_limit", false, 1.0, -1.0,  -1.0,  -1.0},
        {"sim_zero",         false, 1.0,  0.0,   0.0,   0.0},
        {"sim_limit_2_5",    false, 2.5,  2.0,   2.0,   2.0},
        {"rev_within",       true,  1.0,  0.5,   0.5,  -0.5},
        {"rev_above",        true,  1.0,  3.0,   1.0,  -1.0},
        {"rev_negative",     true,  1.0, -0.25, -0.25,  0.25},
    };

    int fails = 0;
    int total = 0;

    for(const auto& c : cases){

        double got_ret = 0.0;
        double got_speed = 0.0;

        if(c.reversed){
            ReversedMotor rm(c.label, c.limit);
            Motor &m = rm;
            got_ret = m.command(c.cmd);
            got_speed = m.speed();
        }
        else{
            SimMotor sm(c.label, c.limit);
            Motor &m = sm;
            got_ret = m.command(c.cmd);
            got_speed = m.speed();
        }

        total += 1;
        if(got_ret != c.want_ret || got_speed != c.want_speed){
            std::cout   << "FAIL " << c.label
                        << ": got " << got_ret << " " << got_speed
                        << " expected " << c.want_ret << " " << c.want_speed << std::endl;

            ++fails;
        }
        else{
            std::cout << "ok " << c.label << std::endl;
        }
    }

    SimMotor fresh("fresh_sim", 1.0);
    Motor &fresh_ref = fresh;
    double fresh_speed = fresh_ref.speed();

    total += 1;
    if(fresh_speed != 0.0){
        std::cout   << "FAIL fresh_sim: got " << fresh_speed
                    << " expected 0" << std::endl;
        ++fails;
    }
    else{
        std::cout << "ok fresh_sim" << std::endl;
    }

    std::cout << (total-fails) << "/" << total << " passed" << std::endl;

    return fails != 0;
}
