/**
 * BRAINBURN Interpreter & Virtual Machine
 * "Tiny code. Raw machine. Burn your brain."
 * 
 * Language: BRAINBURN
 * Version: 1.0.0
 * License: MIT
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstdint>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <unordered_map>

namespace brainburn {

const std::string VERSION = "1.1.0";

enum Opcode : char {
    OP_RIGHT   = '>', // STOKE, PROWL, >
    OP_LEFT    = '<', // QUENCH, RETREAT, <
    OP_INC     = '+', // IGNITE, KINDLE, +
    OP_DEC     = '-', // SNUFF, DOUSE, -
    OP_FUSE    = '*', // SMELT, FUSE, *
    OP_SWAP    = '!', // BLISTER, TWIST, !
    OP_BRANCH  = '?', // SCORCH, WARP, ?
    OP_OUTPUT  = '.', // SCREAM, EMIT, .
    OP_INPUT   = ',', // DEVOUR, CONSUME, ,
};

struct VM {
    uint8_t memory[256];
    uint8_t dp;          // Data pointer (0..255, wraps)
    uint8_t acc;         // Accumulator (0..255, wraps)
    bool flag_z;         // Zero flag
    bool flag_c;         // Carry flag
    size_t pc;           // Program Counter
    uint64_t step_count; // Number of executed instructions

    VM() {
        reset();
    }

    void reset() {
        std::memset(memory, 0, sizeof(memory));
        dp = 0;
        acc = 0;
        flag_z = true;
        flag_c = false;
        pc = 0;
        step_count = 0;
    }
};

enum class RunMode {
    NORMAL,
    DEBUG_TRACE,
    STEP_INTERACTIVE
};

struct Options {
    std::string filename;
    std::string inline_code;
    RunMode mode = RunMode::NORMAL;
    uint64_t max_steps = 10000000; // 10M steps max protection
    bool show_version = false;
    bool show_help = false;
};

// Map keywords to opcodes
static const std::unordered_map<std::string, char> KEYWORDS = {
    {"STOKE",    OP_RIGHT},
    {"PROWL",    OP_RIGHT},
    {"RIGHT",    OP_RIGHT},
    {"QUENCH",   OP_LEFT},
    {"RETREAT",  OP_LEFT},
    {"LEFT",     OP_LEFT},
    {"IGNITE",   OP_INC},
    {"KINDLE",   OP_INC},
    {"INC",      OP_INC},
    {"SNUFF",    OP_DEC},
    {"DOUSE",    OP_DEC},
    {"DEC",      OP_DEC},
    {"SMELT",    OP_FUSE},
    {"FUSE",     OP_FUSE},
    {"MELT",     OP_FUSE},
    {"BLISTER",  OP_SWAP},
    {"TWIST",    OP_SWAP},
    {"SWAP",     OP_SWAP},
    {"SCORCH",   OP_BRANCH},
    {"WARP",     OP_BRANCH},
    {"BRANCH",   OP_BRANCH},
    {"SCREAM",   OP_OUTPUT},
    {"EMIT",     OP_OUTPUT},
    {"OUT",      OP_OUTPUT},
    {"DEVOUR",   OP_INPUT},
    {"CONSUME",  OP_INPUT},
    {"INP",      OP_INPUT},
    {"IN",       OP_INPUT}
};

static inline std::string to_upper(const std::string& s) {
    std::string res = s;
    for (char& c : res) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return res;
}

// Tokenize & compile BRAINBURN source into executable opcode string
std::string parse_source(const std::string& source) {
    std::string code;
    size_t i = 0;
    size_t len = source.size();

    while (i < len) {
        // Skip whitespace
        if (std::isspace(static_cast<unsigned char>(source[i]))) {
            i++;
            continue;
        }

        // Line comment with # or //
        if (source[i] == '#') {
            while (i < len && source[i] != '\n') i++;
            continue;
        }
        if (i + 1 < len && source[i] == '/' && source[i+1] == '/') {
            while (i < len && source[i] != '\n') i++;
            continue;
        }

        // Block comment /* ... */
        if (i + 1 < len && source[i] == '/' && source[i+1] == '*') {
            i += 2;
            while (i + 1 < len && !(source[i] == '*' && source[i+1] == '/')) {
                i++;
            }
            if (i + 1 < len) i += 2;
            continue;
        }

        // Word keyword (e.g., IGNITE, BLISTER, STOKE, etc.)
        if (std::isalpha(static_cast<unsigned char>(source[i]))) {
            size_t start = i;
            while (i < len && std::isalpha(static_cast<unsigned char>(source[i]))) {
                i++;
            }
            std::string word = to_upper(source.substr(start, i - start));

            // Check if keyword is valid
            auto it = KEYWORDS.find(word);
            if (it != KEYWORDS.end()) {
                char op = it->second;

                // Check for optional multiplier (e.g., IGNITE 8, IGNITE*8, IGNITE(8))
                size_t p = i;
                while (p < len && (std::isspace(static_cast<unsigned char>(source[p])) || source[p] == '*' || source[p] == 'x' || source[p] == '(')) {
                    p++;
                }
                size_t num_start = p;
                while (p < len && std::isdigit(static_cast<unsigned char>(source[p]))) {
                    p++;
                }

                uint32_t count = 1;
                if (p > num_start) {
                    try {
                        count = std::stoul(source.substr(num_start, p - num_start));
                        i = p;
                        if (i < len && source[i] == ')') i++; // close paren if present
                    } catch (...) {
                        count = 1;
                    }
                }

                code.append(count, op);
            }
            continue;
        }

        // Single symbol opcodes (><+-*!?.,)
        char c = source[i];
        if (c == '>' || c == '<' || c == '+' || c == '-' || c == '*' ||
            c == '!' || c == '?' || c == '.' || c == ',') {
            i++;

            // Check for optional multiplier after symbol (+8, -48, etc.)
            size_t p = i;
            while (p < len && (std::isspace(static_cast<unsigned char>(source[p])) || source[p] == '*' || source[p] == 'x' || source[p] == '(')) {
                if (source[p] == '\n') break; // Don't cross line for symbol multiplier
                p++;
            }
            size_t num_start = p;
            while (p < len && std::isdigit(static_cast<unsigned char>(source[p]))) {
                p++;
            }

            uint32_t count = 1;
            if (p > num_start && (p - num_start) <= 6) {
                try {
                    count = std::stoul(source.substr(num_start, p - num_start));
                    i = p;
                    if (i < len && source[i] == ')') i++;
                } catch (...) {
                    count = 1;
                }
            }

            code.append(count, c);
            continue;
        }

        // Unknown character - ignore
        i++;
    }

    return code;
}

void print_help(const char* prog_name) {
    std::cout << "BRAINBURN — Tiny code. Raw machine. Burn your brain.\n"
              << "Usage: " << prog_name << " [options] <program.bb>\n\n"
              << "Options:\n"
              << "  -d, --debug        Run in debug trace mode (prints state each step)\n"
              << "  -s, --step         Run in interactive single-step debugger\n"
              << "  -e <code>          Execute inline BRAINBURN code string\n"
              << "  -l, --limit <n>    Set max instruction step limit (default: 10,000,000)\n"
              << "  -v, --version      Display BRAINBURN version\n"
              << "  -h, --help         Display this help message\n\n"
              << "Esoteric Custom Words & Opcodes:\n"
              << "  STOKE   / >    Shift DP right (dp = (dp + 1) & 0xFF)\n"
              << "  QUENCH  / <    Shift DP left  (dp = (dp - 1) & 0xFF)\n"
              << "  IGNITE  / +    Increment ACC  (acc = (acc + 1) & 0xFF, updates Z, C)\n"
              << "  SNUFF   / -    Decrement ACC  (acc = (acc - 1) & 0xFF, updates Z, C)\n"
              << "  SMELT   / *    Burn / Fuse    (acc = (acc + mem[dp]) & 0xFF, updates Z, C)\n"
              << "  BLISTER / !    Flip / Swap    (swap(acc, mem[dp]), updates Z)\n"
              << "  SCORCH  / ?    Branch if NZ   (if acc != 0, pc += (int8_t)mem[dp])\n"
              << "  SCREAM  / .    Emit byte      (putchar(acc))\n"
              << "  DEVOUR  / ,    Read byte      (acc = getchar(), updates Z)\n\n"
              << "Multipliers are supported: 'IGNITE 8', 'SNUFF 48', 'STOKE 3'.\n";
}

void dump_state(const VM& vm, const std::string& code, char current_inst) {
    std::cerr << std::dec << "[" << std::setw(6) << std::setfill('0') << vm.step_count << "] "
              << "PC=" << std::setw(4) << std::setfill('0') << vm.pc << " "
              << "DP=0x" << std::hex << std::uppercase << std::setw(2) << std::setfill('0') << (int)vm.dp << " "
              << "ACC=0x" << std::setw(2) << std::setfill('0') << (int)vm.acc
              << " (" << std::dec << std::setw(3) << std::setfill(' ') << (int)vm.acc << ")";

    if (vm.acc >= 32 && vm.acc <= 126) {
        std::cerr << " '" << (char)vm.acc << "' ";
    } else {
        std::cerr << " '.' ";
    }

    std::cerr << "FLAGS=" << (vm.flag_z ? "Z" : "-") << (vm.flag_c ? "C" : "-") << " "
              << "OP='" << current_inst << "' "
              << "MEM[DP]=0x" << std::hex << std::setw(2) << std::setfill('0') << (int)vm.memory[vm.dp]
              << " (signed: " << std::dec << (int)(int8_t)vm.memory[vm.dp] << ")";

    // Print nearby 8 memory cells
    std::cerr << " | NEAR MEM: ";
    int start = (int)vm.dp - 3;
    for (int i = 0; i < 7; ++i) {
        uint8_t addr = (uint8_t)(start + i);
        if (addr == vm.dp) std::cerr << ">";
        else std::cerr << " ";
        std::cerr << std::hex << std::setw(2) << std::setfill('0') << (int)vm.memory[addr];
    }
    std::cerr << std::dec << "\n";
}

int execute(const std::string& code, const Options& opts) {
    if (code.empty()) {
        return 0;
    }

    VM vm;
    size_t code_len = code.size();

    while (vm.pc < code_len) {
        if (vm.step_count >= opts.max_steps) {
            std::cerr << "\n[BRAINBURN ERROR] Execution step limit exceeded (" 
                      << opts.max_steps << " steps). Potential infinite loop halted.\n";
            return 1;
        }

        char inst = code[vm.pc];
        vm.step_count++;

        if (opts.mode == RunMode::DEBUG_TRACE) {
            dump_state(vm, code, inst);
        } else if (opts.mode == RunMode::STEP_INTERACTIVE) {
            dump_state(vm, code, inst);
            std::cerr << "Press ENTER to step, 'c' to continue, 'q' to quit: ";
            std::string line;
            std::getline(std::cin, line);
            if (line == "q" || line == "Q") {
                std::cerr << "[BRAINBURN] Execution terminated by user.\n";
                return 0;
            }
        }

        size_t next_pc = vm.pc + 1;

        switch (inst) {
            case OP_RIGHT: {
                vm.dp = (uint8_t)(vm.dp + 1);
                break;
            }
            case OP_LEFT: {
                vm.dp = (uint8_t)(vm.dp - 1);
                break;
            }
            case OP_INC: {
                uint16_t res = (uint16_t)vm.acc + 1;
                vm.flag_c = (res > 0xFF);
                vm.acc = (uint8_t)res;
                vm.flag_z = (vm.acc == 0);
                break;
            }
            case OP_DEC: {
                vm.flag_c = (vm.acc == 0);
                vm.acc = (uint8_t)(vm.acc - 1);
                vm.flag_z = (vm.acc == 0);
                break;
            }
            case OP_FUSE: {
                uint16_t res = (uint16_t)vm.acc + (uint16_t)vm.memory[vm.dp];
                vm.flag_c = (res > 0xFF);
                vm.acc = (uint8_t)res;
                vm.flag_z = (vm.acc == 0);
                break;
            }
            case OP_SWAP: {
                uint8_t temp = vm.acc;
                vm.acc = vm.memory[vm.dp];
                vm.memory[vm.dp] = temp;
                vm.flag_z = (vm.acc == 0);
                break;
            }
            case OP_BRANCH: {
                if (vm.acc != 0) {
                    int8_t offset = static_cast<int8_t>(vm.memory[vm.dp]);
                    int64_t target_pc = static_cast<int64_t>(vm.pc) + offset;
                    if (target_pc < 0) {
                        next_pc = 0;
                    } else {
                        next_pc = static_cast<size_t>(target_pc);
                    }
                }
                break;
            }
            case OP_OUTPUT: {
                std::cout.put(static_cast<char>(vm.acc));
                std::cout.flush();
                break;
            }
            case OP_INPUT: {
                int c = std::cin.get();
                if (c == EOF) {
                    vm.acc = 0;
                } else {
                    vm.acc = static_cast<uint8_t>(c);
                }
                vm.flag_z = (vm.acc == 0);
                break;
            }
            default:
                break;
        }

        vm.pc = next_pc;
    }

    return 0;
}

} // namespace brainburn

int main(int argc, char* argv[]) {
    brainburn::Options opts;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-h" || arg == "--help") {
            opts.show_help = true;
        } else if (arg == "-v" || arg == "--version") {
            opts.show_version = true;
        } else if (arg == "-d" || arg == "--debug") {
            opts.mode = brainburn::RunMode::DEBUG_TRACE;
        } else if (arg == "-s" || arg == "--step") {
            opts.mode = brainburn::RunMode::STEP_INTERACTIVE;
        } else if (arg == "-e" && i + 1 < argc) {
            opts.inline_code = argv[++i];
        } else if ((arg == "-l" || arg == "--limit") && i + 1 < argc) {
            opts.max_steps = std::strtoull(argv[++i], nullptr, 10);
        } else if (arg[0] == '-') {
            std::cerr << "Unknown option: " << arg << "\nRun 'brainburn --help' for usage.\n";
            return 1;
        } else {
            opts.filename = arg;
        }
    }

    if (opts.show_help) {
        brainburn::print_help(argv[0]);
        return 0;
    }

    if (opts.show_version) {
        std::cout << "BRAINBURN v" << brainburn::VERSION << "\n";
        return 0;
    }

    std::string raw_source;

    if (!opts.inline_code.empty()) {
        raw_source = opts.inline_code;
    } else if (!opts.filename.empty()) {
        std::ifstream file(opts.filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open source file '" << opts.filename << "'\n";
            return 1;
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        raw_source = buffer.str();
    } else {
        std::cerr << "Error: No input file specified.\nUsage: " << argv[0] << " [options] <program.bb>\n";
        return 1;
    }

    std::string clean_code = brainburn::parse_source(raw_source);
    return brainburn::execute(clean_code, opts);
}

