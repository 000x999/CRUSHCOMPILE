#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "lexer_core/lexer.hpp" 

std::string sanitize_lexeme(std::string text) {
  std::string result = "";
  for (char c : text) {
    if (c == '\n') {
        result += "\\n";
    } else {
        result += c;
    }
  }
  return result;
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Usage: " << argv[0] << " <filename.src>" << std::endl;
    return 1;
  }

  std::string arg_filename        = argv[1];
  std::string extracted_base_name = arg_filename;
  size_t last_dot                 = arg_filename.find_last_of(".");
 
  if (last_dot != std::string::npos) {
    extracted_base_name = arg_filename.substr(0, last_dot);
  }

  std::vector<std::string> files_to_process = {
    extracted_base_name
  };

  std::string path_prefix = "";

  for (const std::string& base_name : files_to_process) {
    std::string input_filename  = path_prefix + base_name + ".src";
    std::string tokens_filename = path_prefix + base_name + ".outlextokens";
    std::string errors_filename = path_prefix + base_name + ".outlexerrors";
    std::string flaci_filename  = base_name + ".outlextokensflaci";

    std::ofstream tokens_file (tokens_filename);
    std::ofstream errors_file (errors_filename);
    std::ofstream flaci_file  (flaci_filename);

    if (!tokens_file.is_open() || !errors_file.is_open() || !flaci_file.is_open()) {
      std::cerr << "ERROR CREATING OUTPUT FILES: " << input_filename << std::endl;
      continue;
    }

    crush_lex::lexer lexer;
    lexer.source_file.open(input_filename);
    
    if (!lexer.source_file.is_open()) {
      std::cerr << "FNF: " << input_filename << std::endl;
      tokens_file .close(); 
      errors_file .close(); 
      flaci_file  .close();
      continue;
    }

    std::cout << "WORKING: " << input_filename << "..." << std::endl;

    while (true) {
      crush_lex::token input_token = lexer.next_token();

      if (input_token.type == crush_lex::token_table::END_OF_FILE) {
        break;
      }

      if (input_token.type == crush_lex::token_table::ERROR) {
        errors_file << "[ Error :: " << input_token.error_message << " " << input_token.lexeme << " at line :: " << input_token.error_line << " ]" << std::endl;
      }else{
        std::string type_str = crush_lex::lexer::token_to_string(input_token.type);
        std::string clean_lexeme = sanitize_lexeme(input_token.lexeme);

        tokens_file << "[ " << type_str << ", " << clean_lexeme << ", " << input_token.error_line << " ]" << std::endl;
        flaci_file  << "[ " << type_str << ":" << clean_lexeme << " ]";
      }
    }

    lexer.source_file .close();
    tokens_file       .close();
    errors_file       .close();
    flaci_file        .close();
    
    std::cout << "GEN COMPLETED FOR: " << base_name << std::endl;
  }
  return 0;
}
