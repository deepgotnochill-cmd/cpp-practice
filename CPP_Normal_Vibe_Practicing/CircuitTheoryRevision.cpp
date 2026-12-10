
#include <iostream>
#include <cmath>
#include <iomanip>
#include <complex>
#include <vector>
#include <string>
#include <limits>

using namespace std;

const double PI = acos(-1.0);

// Safe numerical input
double read(string message) {
    double x;
    while (true) {
        cout << message;
        if (cin >> x && isfinite(x))
            return x;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again.\n";
    }
}

double positive(string message) {
    double x;
    do {
        x = read(message);
        if (x <= 0)
            cout << "Enter a positive value.\n";
    } while (x <= 0);
    return x;
}

void heading(string name) {
    cout << "\n========================================\n";
    cout << name << endl;
    cout << "========================================\n";
}

// 1. Ohm's Law
void ohmsLaw() {
    heading("OHM'S LAW");

    cout << "V = IR | I = V/R | R = V/I\n";

    double V = read("Voltage (V): ");
    double R = positive("Resistance (ohm): ");

    double I = V / R;

    cout << "Current = " << I << " A\n";
    cout << "Power = " << V * I << " W\n";
    cout << "P = VI = I^2R = V^2/R\n";
}

// 2. Series and Parallel Resistance
void resistance() {
    heading("RESISTANCE NETWORK");

    int n = static_cast<int>(read("Number of resistors: "));

    if (n <= 0) return;

    double series = 0, reciprocal = 0;

    for (int i = 0; i < n; i++) {
        double R = positive("Resistance R"
                            + to_string(i + 1) + ": ");

        series += R;
        reciprocal += 1.0 / R;
    }

    cout << "Series equivalent = " << series << " ohm\n";
    cout << "Parallel equivalent = "
         << 1.0 / reciprocal << " ohm\n";

    cout << "\nRemember:\n";
    cout << "Series: Same current\n";
    cout << "Parallel: Same voltage\n";
}

// 3. Kirchhoff's Current Law
void KCL() {
    heading("KIRCHHOFF'S CURRENT LAW");

    cout << "Total incoming current = Total outgoing current\n";

    double I1 = read("Incoming current I1: ");
    double I2 = read("Incoming current I2: ");
    double I3 = read("Outgoing current I3: ");

    double I4 = I1 + I2 - I3;

    cout << "Unknown outgoing current = " << I4 << " A\n";

    if (I4 < 0)
        cout << "Actual direction is opposite to assumed direction.\n";
}

// 4. Kirchhoff's Voltage Law
void KVL() {
    heading("KIRCHHOFF'S VOLTAGE LAW");

    cout << "Algebraic sum of voltages in a loop = 0\n";

    double V = read("Source voltage: ");
    double R1 = positive("R1: ");
    double R2 = positive("R2: ");
    double R3 = positive("R3: ");

    double I = V / (R1 + R2 + R3);

    cout << "Equation: V - IR1 - IR2 - IR3 = 0\n";
    cout << "Loop current = " << I << " A\n";
    cout << "Voltage across R1 = " << I * R1 << " V\n";
    cout << "Voltage across R2 = " << I * R2 << " V\n";
    cout << "Voltage across R3 = " << I * R3 << " V\n";
}

// 5. Voltage and Current Divider
void divider() {
    heading("VOLTAGE AND CURRENT DIVIDER");

    double V = read("Supply voltage: ");
    double I = read("Total current for parallel network: ");
    double R1 = positive("R1: ");
    double R2 = positive("R2: ");

    cout << "\nSeries voltage division:\n";
    cout << "V1 = " << V * R1 / (R1 + R2) << " V\n";
    cout << "V2 = " << V * R2 / (R1 + R2) << " V\n";

    cout << "\nParallel current division:\n";
    cout << "I1 = " << I * R2 / (R1 + R2) << " A\n";
    cout << "I2 = " << I * R1 / (R1 + R2) << " A\n";
}

// 6. Thevenin and Norton Theorems
void theveninNorton() {
    heading("THEVENIN AND NORTON THEOREMS");

    cout << "Circuit: Vs -- R1 -- Output\n";
    cout << "R2 connects output to ground.\n";
    cout << "Load RL connects across R2.\n\n";

    double Vs = read("Source voltage: ");
    double R1 = positive("R1: ");
    double R2 = positive("R2: ");
    double RL = positive("Load resistance: ");

    double Vth = Vs * R2 / (R1 + R2);
    double Rth = R1 * R2 / (R1 + R2);
    double IN = Vth / Rth;
    double IL = Vth / (Rth + RL);

    cout << "Vth = " << Vth << " V\n";
    cout << "Rth = " << Rth << " ohm\n";
    cout << "Norton current = " << IN << " A\n";
    cout << "Norton resistance = " << Rth << " ohm\n";
    cout << "Load current = " << IL << " A\n";
    cout << "Load voltage = " << IL * RL << " V\n";
    cout << "Load power = " << IL * IL * RL << " W\n";

    cout << "\nExam steps:\n";
    cout << "1. Remove load resistance.\n";
    cout << "2. Calculate open circuit voltage Vth.\n";
    cout << "3. Deactivate independent sources.\n";
    cout << "4. Find equivalent resistance Rth.\n";
    cout << "5. Reconnect load.\n";

    cout << "\nIdeal voltage source -> Short circuit\n";
    cout << "Ideal current source -> Open circuit\n";
    cout << "Dependent sources remain active.\n";
}

// 7. Maximum Power Transfer
void maximumPower() {
    heading("MAXIMUM POWER TRANSFER");

    double Vth = read("Thevenin voltage: ");
    double Rth = positive("Thevenin resistance: ");

    double RL = Rth;
    double Pmax = Vth * Vth / (4 * Rth);

    cout << "Optimum RL = " << RL << " ohm\n";
    cout << "Maximum power = " << Pmax << " W\n";
    cout << "DC resistive matching: RL = Rth\n";
    cout << "Efficiency at resistive matching = 50%\n";
    cout << "AC matching: ZL = conjugate(Zth)\n";
}

// 8. Mesh Analysis
void meshAnalysis() {
    heading("TWO LOOP MESH ANALYSIS");

    cout << "Both mesh currents assumed clockwise.\n";

    double R1 = positive("Exclusive resistance in mesh 1: ");
    double R2 = positive("Exclusive resistance in mesh 2: ");
    double R3 = positive("Shared resistance: ");
    double V1 = read("Net voltage rise in mesh 1: ");
    double V2 = read("Net voltage rise in mesh 2: ");

    // (R1+R3)I1 - R3I2 = V1
    // -R3I1 + (R2+R3)I2 = V2

    double a = R1 + R3;
    double b = -R3;
    double c = -R3;
    double d = R2 + R3;

    double D = a * d - b * c;

    double I1 = (V1 * d - b * V2) / D;
    double I2 = (a * V2 - c * V1) / D;

    cout << "\nMesh equations:\n";
    cout << a << "I1 - " << R3 << "I2 = " << V1 << endl;
    cout << "-" << R3 << "I1 + " << d
         << "I2 = " << V2 << endl;

    cout << "I1 = " << I1 << " A\n";
    cout << "I2 = " << I2 << " A\n";
    cout << "Shared branch current (mesh 1 direction) = "
         << I1 - I2 << " A\n";
}

// 9. Nodal Analysis
void nodalAnalysis() {
    heading("NODAL ANALYSIS");

    cout << "V1 -- R1 -- Node V -- R2 -- V2\n";
    cout << "Node V connects to ground through R3.\n";

    double V1 = read("Known voltage V1: ");
    double V2 = read("Known voltage V2: ");
    double R1 = positive("R1: ");
    double R2 = positive("R2: ");
    double R3 = positive("R3: ");

    double V = (V1 / R1 + V2 / R2)
               / (1 / R1 + 1 / R2 + 1 / R3);

    cout << "\nKCL equation:\n";
    cout << "(V-V1)/R1 + (V-V2)/R2 + V/R3 = 0\n";

    cout << "Unknown node voltage = " << V << " V\n";
    cout << "Current from node to ground = "
         << V / R3 << " A\n";
}

// 10. Superposition Theorem
void superposition() {
    heading("SUPERPOSITION THEOREM");

    double V1 = read("First source (signed voltage): ");
    double V2 = read("Second source (signed voltage): ");
    double R = positive("Total series resistance: ");

    double I1 = V1 / R;
    double I2 = V2 / R;

    cout << "Contribution of source 1 = " << I1 << " A\n";
    cout << "Contribution of source 2 = " << I2 << " A\n";
    cout << "Total current = " << I1 + I2 << " A\n";

    cout << "\nApplicable to linear circuits.\n";
    cout << "Superpose voltage and current, NOT power.\n";
    cout << "Deactivate other independent sources.\n";
}

// 11. AC Series RLC Circuit
void ACAnalysis() {
    heading("AC SERIES RLC CIRCUIT");

    double V = positive("RMS voltage: ");
    double f = positive("Frequency (Hz): ");
    double R = positive("Resistance (ohm): ");
    double L = positive("Inductance (H): ");
    double C = positive("Capacitance (F): ");

    double w = 2 * PI * f;
    double XL = w * L;
    double XC = 1 / (w * C);

    complex<double> Z(R, XL - XC);
    complex<double> I = complex<double>(V, 0) / Z;

    double phase = arg(Z);
    double pf = cos(phase);

    double P = V * abs(I) * pf;
    double Q = V * abs(I) * sin(phase);
    double S = V * abs(I);

    cout << "\nXL = " << XL << " ohm\n";
    cout << "XC = " << XC << " ohm\n";
    cout << "Complex impedance = " << Z << endl;
    cout << "|Z| = " << abs(Z) << " ohm\n";
    cout << "RMS current = " << abs(I) << " A\n";
    cout << "Impedance phase = "
         << phase * 180 / PI << " degrees\n";
    cout << "Power factor = " << pf << endl;
    cout << "Active power P = " << P << " W\n";
    cout << "Reactive power Q = " << Q << " VAR\n";
    cout << "Apparent power S = " << S << " VA\n";

    if (XL > XC)
        cout << "Inductive: Current lags voltage.\n";
    else if (XC > XL)
        cout << "Capacitive: Current leads voltage.\n";
    else
        cout << "Resonance: Unity power factor.\n";
}

// 12. Series Resonance
void resonance() {
    heading("SERIES RLC RESONANCE");

    double R = positive("Resistance (ohm): ");
    double L = positive("Inductance (H): ");
    double C = positive("Capacitance (F): ");

    double fr = 1 / (2 * PI * sqrt(L * C));
    double Q = 2 * PI * fr * L / R;
    double BW = R / (2 * PI * L);

    cout << "Resonant frequency = " << fr << " Hz\n";
    cout << "Quality factor = " << Q << endl;
    cout << "Bandwidth = " << BW << " Hz\n";

    cout << "\nAt series resonance:\n";
    cout << "XL = XC\n";
    cout << "Z = R (minimum impedance)\n";
    cout << "Current is maximum.\n";
    cout << "Power factor = 1\n";
    cout << "Q = fr/BW\n";
}

// 13. RC Transient Response
void RCTransient() {
    heading("RC TRANSIENT RESPONSE");

    double V0 = read("Initial capacitor voltage: ");
    double Vf = read("Final capacitor voltage: ");
    double R = positive("Equivalent resistance (ohm): ");
    double C = positive("Capacitance (F): ");
    double t = read("Time (seconds): ");

    if (t < 0) return;

    double tau = R * C;
    double Vc = Vf + (V0 - Vf) * exp(-t / tau);

    cout << "Time constant = " << tau << " s\n";
    cout << "Capacitor voltage = " << Vc << " V\n";

    cout << "\nGeneral equation:\n";
    cout << "Vc(t) = Vf + (V0-Vf)*exp(-t/RC)\n";
    cout << "At 1 tau: 63.2% of transition completed.\n";
    cout << "At 5 tau: 99.3% completed.\n";
    cout << "Capacitor voltage cannot jump without impulse current.\n";
    cout << "At DC steady state: Capacitor is open circuit.\n";
}

// 14. RL Transient Response
void RLTransient() {
    heading("RL TRANSIENT RESPONSE");

    double I0 = read("Initial inductor current: ");
    double If = read("Final inductor current: ");
    double R = positive("Equivalent resistance (ohm): ");
    double L = positive("Inductance (H): ");
    double t = read("Time (seconds): ");

    if (t < 0) return;

    double tau = L / R;
    double I = If + (I0 - If) * exp(-t / tau);

    cout << "Time constant = " << tau << " s\n";
    cout << "Inductor current = " << I << " A\n";

    cout << "\nGeneral equation:\n";
    cout << "I(t) = If + (I0-If)*exp(-tR/L)\n";
    cout << "Inductor current cannot jump without impulse voltage.\n";
    cout << "At DC steady state: Ideal inductor is short circuit.\n";
}

// 15. Star-Delta Transformation
void starDelta() {
    heading("STAR DELTA TRANSFORMATION");

    double RAB = positive("Delta resistance RAB: ");
    double RBC = positive("Delta resistance RBC: ");
    double RCA = positive("Delta resistance RCA: ");

    double sum = RAB + RBC + RCA;

    double RA = RAB * RCA / sum;
    double RB = RAB * RBC / sum;
    double RC = RBC * RCA / sum;

    cout << "Equivalent star RA = " << RA << " ohm\n";
    cout << "Equivalent star RB = " << RB << " ohm\n";
    cout << "Equivalent star RC = " << RC << " ohm\n";

    double p = RA * RB + RB * RC + RC * RA;

    cout << "\nReverse conversion:\n";
    cout << "Delta RAB = " << p / RC << " ohm\n";
    cout << "Delta RBC = " << p / RA << " ohm\n";
    cout << "Delta RCA = " << p / RB << " ohm\n";
}

// 16. Rapid Formula Revision
void formulaSheet() {
    heading("ULTIMATE FORMULA SHEET");

    cout << R"(
DC CIRCUITS
-----------
V = IR
P = VI = I^2R = V^2/R
Energy = Power * Time
Rseries = R1 + R2 + ...
Rparallel = 1/(1/R1 + 1/R2 + ...)

NETWORK THEOREMS
----------------
Vth = Open circuit voltage
IN = Short circuit current
Rth = RN
Vth = IN * Rth
IL = Vth/(Rth + RL)
Pmax = Vth^2/(4Rth)
Maximum DC power: RL = Rth

AC CIRCUITS
-----------
w = 2*pi*f
XL = wL
XC = 1/(wC)
ZR = R
ZL = jwL
ZC = -j/(wC)
Zseries = R + j(XL-XC)
|Z| = sqrt(R^2 + (XL-XC)^2)
tan(phi) = (XL-XC)/R
Power factor = cos(phi)

For sinusoidal signals:
Vrms = Vm/sqrt(2)
Irms = Im/sqrt(2)

AC POWER
--------
P = Vrms*Irms*cos(phi)
Q = Vrms*Irms*sin(phi)
S = Vrms*Irms
S^2 = P^2 + Q^2

SERIES RESONANCE
----------------
fr = 1/(2*pi*sqrt(LC))
Q = wr*L/R
BW = R/(2*pi*L)
Q = fr/BW

TRANSIENTS
----------
RC time constant = RC
RL time constant = L/R

x(t) = x(final)
     + [x(initial)-x(final)]*exp(-t/tau)

STORED ENERGY
-------------
Capacitor: W = 0.5*C*V^2
Inductor:  W = 0.5*L*I^2

TWO PORT NETWORKS
-----------------
Z parameters:
V1 = Z11*I1 + Z12*I2
V2 = Z21*I1 + Z22*I2

Y parameters:
I1 = Y11*V1 + Y12*V2
I2 = Y21*V1 + Y22*V2

Reciprocal network:
Z12 = Z21
Y12 = Y21

Symmetrical network:
Z11 = Z22
Y11 = Y22
)";
}

// 17. Exam Quiz
struct Question {
    string question;
    string options;
    int answer;
    string explanation;
};

void examQuiz() {
    heading("CIRCUIT THEORY MOCK TEST");

    vector<Question> questions = {
        {
            "KCL is based on conservation of?",
            "1. Energy\n2. Charge\n3. Momentum",
            2, "Charge cannot accumulate indefinitely at an ideal node."
        },
        {
            "KVL is based on conservation of?",
            "1. Energy\n2. Charge\n3. Mass",
            1, "Algebraic voltage sum around a lumped circuit loop is zero."
        },
        {
            "Two 10 ohm resistors in parallel give?",
            "1. 20 ohm\n2. 10 ohm\n3. 5 ohm",
            3, "R = (10*10)/(10+10) = 5 ohm."
        },
        {
            "Thevenin voltage is?",
            "1. Open circuit voltage\n2. Short circuit voltage\n3. Zero",
            1, "Vth is measured across open load terminals."
        },
        {
            "Norton current is?",
            "1. Open circuit current\n2. Short circuit current\n3. Zero",
            2, "IN is the current through shorted output terminals."
        },
        {
            "Maximum DC power occurs when?",
            "1. RL=0\n2. RL=2Rth\n3. RL=Rth",
            3, "Resistive load matching maximizes power."
        },
        {
            "At series resonance, impedance is?",
            "1. Minimum\n2. Maximum\n3. Infinite",
            1, "XL and XC cancel, leaving Z=R."
        },
        {
            "In a pure inductor, current?",
            "1. Leads by 90 degrees\n2. Lags by 90 degrees\n3. In phase",
            2, "Voltage leads current in an inductor."
        },
        {
            "In a pure capacitor, current?",
            "1. Leads by 90 degrees\n2. Lags by 90 degrees\n3. In phase",
            1, "Current leads voltage in a capacitor."
        },
        {
            "RC time constant is?",
            "1. R/C\n2. RC\n3. C/R",
            2, "Tau = RC seconds."
        },
        {
            "RL time constant is?",
            "1. RL\n2. R/L\n3. L/R",
            3, "Tau = L/R seconds."
        },
        {
            "Superposition directly applies to?",
            "1. Power\n2. Voltage and current\n3. Energy",
            2, "Power is a nonlinear function of voltage or current."
        },
        {
            "An ideal capacitor at DC steady state behaves as?",
            "1. Short circuit\n2. Open circuit\n3. Voltage source",
            2, "Current is zero when capacitor voltage is constant."
        },
        {
            "An ideal inductor at DC steady state behaves as?",
            "1. Open circuit\n2. Capacitor\n3. Short circuit",
            3, "Voltage is zero when inductor current is constant."
        },
        {
            "Reciprocal two-port network condition?",
            "1. Z12=Z21\n2. Z11=0\n3. Z22=0",
            1, "Transfer impedances are equal."
        },
        {
            "Power factor at series resonance?",
            "1. Zero\n2. 0.5\n3. Unity",
            3, "Voltage and current are in phase."
        },
        {
            "An ideal independent voltage source is deactivated by?",
            "1. Open circuit\n2. Short circuit\n3. Capacitor",
            2, "Zero voltage implies an ideal short circuit."
        },
        {
            "An ideal independent current source is deactivated by?",
            "1. Short circuit\n2. Resistor\n3. Open circuit",
            3, "Zero current implies an ideal open circuit."
        },
        {
            "Mesh analysis primarily uses?",
            "1. KVL\n2. KCL\n3. Superposition",
            1, "Mesh equations are constructed using KVL."
        },
        {
            "Nodal analysis primarily uses?",
            "1. KVL\n2. KCL\n3. Maximum power theorem",
            2, "Node equations are constructed using KCL."
        }
    };

    int score = 0;

    for (size_t i = 0; i < questions.size(); i++) {
        cout << "\nQ" << i + 1 << ". "
             << questions[i].question << endl;

        cout << questions[i].options << endl;

        double answer = read("Your answer: ");

        if (answer == questions[i].answer) {
            cout << "CORRECT!\n";
            score++;
        } else {
            cout << "INCORRECT. Correct option: "
                 << questions[i].answer << endl;
        }

        cout << questions[i].explanation << endl;
    }

    double percentage = 100.0 * score / questions.size();

    heading("EXAM PERFORMANCE");

    cout << "Score: " << score << "/"
         << questions.size() << endl;

    cout << "Accuracy: " << percentage << "%\n";

    if (percentage >= 90)
        cout << "Excellent theoretical recall!\n";
    else if (percentage >= 75)
        cout << "Good. Revise your incorrect answers.\n";
    else if (percentage >= 50)
        cout << "More revision required.\n";
    else
        cout << "Revise fundamentals and retry.\n";
}

// Main Program
int main() {
    cout << fixed << setprecision(4);

    int choice;

    do {
        heading("CIRCUIT THEORY REVISION ENGINE");

        cout << "Developed by Deep Datta Chaudhury\n";
        cout << "Electronics | Semester 1\n\n";

        cout << "1.  Ohm's Law and Power\n";
        cout << "2.  Series and Parallel Resistance\n";
        cout << "3.  Kirchhoff's Current Law\n";
        cout << "4.  Kirchhoff's Voltage Law\n";
        cout << "5.  Voltage and Current Divider\n";
        cout << "6.  Thevenin and Norton Theorems\n";
        cout << "7.  Maximum Power Transfer\n";
        cout << "8.  Mesh Analysis\n";
        cout << "9.  Nodal Analysis\n";
        cout << "10. Superposition Theorem\n";
        cout << "11. AC Circuit Analysis\n";
        cout << "12. Series Resonance\n";
        cout << "13. RC Transient Response\n";
        cout << "14. RL Transient Response\n";
        cout << "15. Star Delta Transformation\n";
        cout << "16. Complete Formula Sheet\n";
        cout << "17. Exam Mock Test (20 MCQs)\n";
        cout << "0.  Exit\n";

        choice = static_cast<int>(read("\nSelect topic: "));

        switch (choice) {
            case 1: ohmsLaw(); break;
            case 2: resistance(); break;
            case 3: KCL(); break;
            case 4: KVL(); break;
            case 5: divider(); break;
            case 6: theveninNorton(); break;
            case 7: maximumPower(); break;
            case 8: meshAnalysis(); break;
            case 9: nodalAnalysis(); break;
            case 10: superposition(); break;
            case 11: ACAnalysis(); break;
            case 12: resonance(); break;
            case 13: RCTransient(); break;
            case 14: RLTransient(); break;
            case 15: starDelta(); break;
            case 16: formulaSheet(); break;
            case 17: examQuiz(); break;
            case 0:
                cout << "\nGood luck for your examination, Deep!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
