#include "lexer_core/lexer.hpp"

crush_lex::token crush_lex::lexer::next_token(){
  state_table curr_state  = crush_lex::state_table::start_state;
  std::string curr_lexeme = ""; 
  char        curr_char;
  int         comment_start_line = curr_line;
  
  while(next_character(curr_char)){
    switch(curr_state){
      case crush_lex::state_table::start_state:
        if(std::isspace(curr_char)){
          continue; 
        }else if(std::isalpha(curr_char)){
          curr_state   = crush_lex::state_table::id_state; 
          curr_lexeme += curr_char; 
        }else if(std::isdigit(curr_char) && curr_char != '0'){
          curr_state   = crush_lex::state_table::int_nonzero_state; 
          curr_lexeme += curr_char; 
        }else if(curr_char == '0'){
          curr_state   = crush_lex::state_table::int_zero_state; 
          curr_lexeme += curr_char;  
        }else if(curr_char == '/'){
          comment_start_line = curr_line;
          curr_state         = crush_lex::state_table::slash_start_state; 
          curr_lexeme       += curr_char; 
        }else if(curr_char == '+') {
          return token(crush_lex::token_table::ADD,           "+", curr_line);
        }else if(curr_char == '-') {
          return token(crush_lex::token_table::SUB,           "-", curr_line);
        }else if(curr_char == '*') {  
          return token(crush_lex::token_table::MUL,           "*", curr_line);
        }else if(curr_char == ';') {
          return token(crush_lex::token_table::SEMI,          ";", curr_line);
        }else if(curr_char == '.') {  
          return token(crush_lex::token_table::DOT,           ".", curr_line);
        }else if(curr_char == '(') {
          return token(crush_lex::token_table::OPENPAR,       "(", curr_line);
        }else if(curr_char == ')') {
          return token(crush_lex::token_table::CLOSEDPAR,     ")", curr_line);
        }else if(curr_char == ',') {
          return token(crush_lex::token_table::COMMA,         ",", curr_line);
        }else if(curr_char == '{') {
          return token(crush_lex::token_table::OPENBRACE,     "{", curr_line);
        }else if(curr_char == '}') {
          return token(crush_lex::token_table::CLOSEDBRACE,   "}", curr_line);
        }else if(curr_char == '[') {
          return token(crush_lex::token_table::OPENBRACKET,   "[", curr_line);
        }else if(curr_char == ']') {
          return token(crush_lex::token_table::CLOSEDBRACKET, "]", curr_line);
       }else if(curr_char == '<'){
          char peek_char; 
          if(peek_next_character(peek_char) && peek_char == '='){
            next_character(curr_char); 
            return token(crush_lex::token_table::LESSQQ, "<=", curr_line); 
          }else if(peek_next_character(peek_char) && peek_char == '>'){
            next_character(curr_char);
            return token(crush_lex::token_table::NOTEQQ, "<>", curr_line); 
          }else{
            return token(crush_lex::token_table::LESSER, "<", curr_line); 
          }
       }else if(curr_char == '>'){
          char peek_char; 
          if(peek_next_character(peek_char) && peek_char == '='){
            next_character(curr_char); 
            return token(crush_lex::token_table::GEQQ, ">=", curr_line); 
          }else{
            return token(crush_lex::token_table::GREATER, ">", curr_line); 
          }
        }else if(curr_char == '='){
          char peek_char;
          if(peek_next_character(peek_char) && peek_char == '='){
            next_character(curr_char); 
            return token(crush_lex::token_table::EQQ, "==", curr_line); 
          }else{
            return token(crush_lex::token_table::ASSIGNOP, "=", curr_line); 
          }
        }else if(curr_char == ':'){
          char peek_char;
          if(peek_next_character(peek_char) && peek_char == ':'){
            next_character(curr_char); 
            return token(crush_lex::token_table::SCOPE, "::", curr_line); 
          }else{
            return token(crush_lex::token_table::COLON, ":", curr_line); 
          }
        }else{
          return token(crush_lex::token_table::ERROR, std::string(1, curr_char), curr_line, "INVALID CHARACTER"); 
        }
        break;
      case crush_lex::state_table::id_state: 
        if(std::isalnum(curr_char) || curr_char == '_'){
          curr_lexeme += curr_char; 
        }else{
          backup_character(curr_char); 
          if(curr_lexeme == "if"){
            return token(crush_lex::token_table::IF, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "then"){
            return token(crush_lex::token_table::THEN, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "else"){
            return token(crush_lex::token_table::ELSE, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "while"){
            return token(crush_lex::token_table::WHILE, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "class"){
            return token(crush_lex::token_table::CLASS, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "integer"){
            return token(crush_lex::token_table::INTEGER_KEY_WORD, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "float"){
            return token(crush_lex::token_table::FLOAT_KEY_WORD, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "do"){
            return token(crush_lex::token_table::DO, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "end"){
            return token(crush_lex::token_table::END, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "public"){
            return token(crush_lex::token_table::PUBLIC, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "private"){
            return token(crush_lex::token_table::PRIVATE, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "or"){
            return token(crush_lex::token_table::OR, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "and"){
            return token(crush_lex::token_table::AND, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "not"){
            return token(crush_lex::token_table::NOT, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "read"){
            return token(crush_lex::token_table::READ, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "write"){
            return token(crush_lex::token_table::WRITE, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "return"){
            return token(crush_lex::token_table::RETURN, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "inherits"){
            return token(crush_lex::token_table::INHERITS, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "local"){
            return token(crush_lex::token_table::LOCAL, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "void"){
            return token(crush_lex::token_table::VOID, curr_lexeme, curr_line); 
          }else if(curr_lexeme == "main"){
            return token(crush_lex::token_table::MAIN, curr_lexeme, curr_line); 
          }
          return token(crush_lex::token_table::ID, curr_lexeme, curr_line); 
        }
        break;

      case crush_lex::state_table::int_nonzero_state:
        if(std::isdigit(curr_char)){
          curr_lexeme += curr_char; 
        }else if(curr_char == '.'){
          curr_state   = crush_lex::state_table::fraction_dot_state;
          curr_lexeme += curr_char;
        }else{
          backup_character(curr_char); 
          return token(crush_lex::token_table::INTEGER, curr_lexeme, curr_line); 
        }
        break;

      case crush_lex::state_table::int_zero_state:
        if(curr_char == '.'){
          curr_state   = crush_lex::state_table::fraction_dot_state; 
          curr_lexeme += curr_char; 
        }else{
          backup_character(curr_char);
          return token(crush_lex::token_table::INTEGER, curr_lexeme, curr_line); 
        }
        break; 
      
      case crush_lex::state_table::fraction_dot_state: 
        if(curr_char == '0'){
          curr_state   = crush_lex::state_table::fraction_zero_state;
          curr_lexeme += curr_char;
        }else if(std::isdigit(curr_char)){
          curr_state   = crush_lex::state_table::fraction_nonzero_state;
          curr_lexeme += curr_char;
        }else{
          return token(crush_lex::token_table::ERROR, curr_lexeme, curr_line, "INVALID FLOAT");
        }
        break;

      case crush_lex::state_table::fraction_nonzero_state:
        if(curr_char == '0'){
          curr_state   = crush_lex::state_table::fraction_trailing_state;
          curr_lexeme += curr_char;
        }else if(std::isdigit(curr_char)){
          curr_lexeme += curr_char;
        }else if(curr_char == 'e'){
          curr_state   = crush_lex::state_table::exponential_start_state;
          curr_lexeme += curr_char;
        }else{
          backup_character(curr_char);
          return token(crush_lex::token_table::FLOAT, curr_lexeme, curr_line);
        }
        break;

      case crush_lex::state_table::fraction_trailing_state:
        if(std::isdigit(curr_char) && curr_char != '0'){
          curr_state   = crush_lex::state_table::fraction_nonzero_state;
          curr_lexeme += curr_char;
        }else if(curr_char == '0'){
          curr_lexeme += curr_char;
        }else{
          return token(crush_lex::token_table::ERROR, curr_lexeme, curr_line, "FLOAT ENDS IN ZERO");
        }
        break;

      case crush_lex::state_table::fraction_zero_state:
        if(curr_char == '0'){
          curr_state   = crush_lex::state_table::fraction_trailing_state;
          curr_lexeme += curr_char;
        }else if(std::isdigit(curr_char)){
          curr_state   = crush_lex::state_table::fraction_nonzero_state;
          curr_lexeme += curr_char;
        }else if(curr_char == 'e'){
          curr_state   = crush_lex::state_table::exponential_start_state;
          curr_lexeme += curr_char;
        }else{
          backup_character(curr_char);
          return token(crush_lex::token_table::FLOAT, curr_lexeme, curr_line);
        }
        break;

      case crush_lex::state_table::exponential_start_state:
        if(curr_char == '+' || curr_char == '-'){
          curr_state   = crush_lex::state_table::exponential_sign_state;
          curr_lexeme += curr_char;
        }else if(curr_char == '0'){
          curr_state   = crush_lex::state_table::exponential_zero_state;
          curr_lexeme += curr_char;
        }else if(std::isdigit(curr_char)){
          curr_state   = crush_lex::state_table::exponential_nonzero_state;
          curr_lexeme += curr_char;
        }else{
          return token(crush_lex::token_table::ERROR, curr_lexeme, curr_line, "INVALID EXPONENT");
        }
        break;

      case crush_lex::state_table::exponential_sign_state:
        if(curr_char == '0'){
          curr_state   = crush_lex::state_table::exponential_zero_state;
          curr_lexeme += curr_char;
        }else if(std::isdigit(curr_char)){
          curr_state   = crush_lex::state_table::exponential_nonzero_state;
          curr_lexeme += curr_char;
        }else{
          return token(crush_lex::token_table::ERROR, curr_lexeme, curr_line, "INVALID EXPONENT");
        }
        break;

      case crush_lex::state_table::exponential_nonzero_state:
        if(std::isdigit(curr_char)){
          curr_lexeme += curr_char;
        }else{
          backup_character(curr_char);
          return token(crush_lex::token_table::FLOAT, curr_lexeme, curr_line);
        }
        break;

      case crush_lex::state_table::exponential_zero_state:
        backup_character(curr_char);
        return token(crush_lex::token_table::FLOAT, curr_lexeme, curr_line);
        break;

      case crush_lex::state_table::slash_start_state:
        if (curr_char == '/') {
          curr_state = crush_lex::state_table::inline_comment_state;
          curr_lexeme += curr_char;
        } else if (curr_char == '*') {
          curr_state = crush_lex::state_table::block_comment_state;
          curr_lexeme += curr_char;
        } else {
          backup_character(curr_char);
          return token(crush_lex::token_table::DIV, "/", curr_line);
        }
        break;
    
      case crush_lex::state_table::inline_comment_state:
        if (curr_char == '\n') {
          return token(crush_lex::token_table::INLINECOMMENT, curr_lexeme, comment_start_line);
        } else {
          curr_lexeme += curr_char;
        }
        break;

      case crush_lex::state_table::block_comment_state:
        curr_lexeme += curr_char;
        if (curr_char == '*') {
          curr_state = crush_lex::state_table::block_comment_end_state;
        }
        break;

      case crush_lex::state_table::block_comment_end_state:
        curr_lexeme += curr_char;
        if (curr_char == '/') {
          return token(crush_lex::token_table::BLOCKCOMMENT, curr_lexeme, comment_start_line);
        } else if (curr_char == '*') {
        } else {
          curr_state = crush_lex::state_table::block_comment_state;
        }
        break;
    }
  }
  if(curr_state == crush_lex::state_table::block_comment_state || curr_state == crush_lex::state_table::block_comment_end_state){
    return token(crush_lex::token_table::ERROR, "", curr_line, "TRAILING BLOCK COMMENT"); 
  }
  if (curr_state == crush_lex::state_table::inline_comment_state) {
    return token(crush_lex::token_table::INLINECOMMENT, curr_lexeme, comment_start_line);
  }
  return token(crush_lex::token_table::END_OF_FILE, "", curr_line); 
}

bool crush_lex::lexer::next_character(char &curr_char){
  if(source_file.get(curr_char)){
    if(curr_char == '\n'){
      curr_line++; 
    }
    return true; 
  }
  return false; 
}

bool crush_lex::lexer::peek_next_character(char &curr_char){
  int next_peek = source_file.peek(); 
  if(next_peek == EOF){
    return false; 
  }
  curr_char = static_cast<char>(next_peek);
  return true; 
}

void crush_lex::lexer::backup_character(char curr_char){
  source_file.putback(curr_char); 
  if(curr_char == '\n'){
    set_line(curr_line - 1);
  }
}

std::string crush_lex::lexer::token_to_string(const token_table &token_type){
  switch(token_type){
    case crush_lex::token_table::ID:               return "id"; 
    case crush_lex::token_table::INTEGER:          return "integer";
    case crush_lex::token_table::FLOAT:            return "float";
    case crush_lex::token_table::IF:               return "if"; 
    case crush_lex::token_table::THEN:             return "then";
    case crush_lex::token_table::ELSE:             return "else";
    case crush_lex::token_table::WHILE:            return "while";
    case crush_lex::token_table::DO:               return "do";
    case crush_lex::token_table::CLASS:            return "class";
    case crush_lex::token_table::INTEGER_KEY_WORD: return "integer_key_word";
    case crush_lex::token_table::FLOAT_KEY_WORD:   return "float_key_word";
    case crush_lex::token_table::END_OF_FILE:      return "END_OF_FILE"; 
    case crush_lex::token_table::READ:             return "read";
    case crush_lex::token_table::WRITE:            return "write";
    case crush_lex::token_table::RETURN:           return "return"; 
    case crush_lex::token_table::INHERITS:         return "inherits";
    case crush_lex::token_table::LOCAL:            return "local";
    case crush_lex::token_table::VOID:             return "void";
    case crush_lex::token_table::PUBLIC:           return "public";
    case crush_lex::token_table::PRIVATE:          return "private";
    case crush_lex::token_table::OR:               return "or";
    case crush_lex::token_table::AND:              return "and";
    case crush_lex::token_table::NOT:              return "not"; 
    case crush_lex::token_table::END:              return "end";
    case crush_lex::token_table::EQQ:              return "eqq";
    case crush_lex::token_table::NOTEQQ:           return "noteqq"; 
    case crush_lex::token_table::LESSER:           return "lesser";
    case crush_lex::token_table::GREATER:          return "greater";
    case crush_lex::token_table::LESSQQ:           return "lessqq";
    case crush_lex::token_table::MAIN:             return "main";
    case crush_lex::token_table::GEQQ:             return "geqq";
    case crush_lex::token_table::ADD:              return "add";
    case crush_lex::token_table::SUB:              return "sub";
    case crush_lex::token_table::MUL:              return "mul"; 
    case crush_lex::token_table::DIV:              return "div";
    case crush_lex::token_table::ASSIGNOP:         return "assignop";
    case crush_lex::token_table::OPENPAR:          return "openpar"; 
    case crush_lex::token_table::CLOSEDPAR:        return "closedpar";
    case crush_lex::token_table::OPENBRACE:        return "openbrace";
    case crush_lex::token_table::CLOSEDBRACE:      return "closedbrace";
    case crush_lex::token_table::OPENBRACKET:      return "openbracket";
    case crush_lex::token_table::CLOSEDBRACKET:    return "closedbracket";
    case crush_lex::token_table::SEMI:             return "semi";
    case crush_lex::token_table::COMMA:            return "comma";
    case crush_lex::token_table::DOT:              return "dot";
    case crush_lex::token_table::COLON:            return "colon";
    case crush_lex::token_table::SCOPE:            return "scope";
    case crush_lex::token_table::ERROR:            return "error";
    case crush_lex::token_table::BLOCKCOMMENT:     return "blockcomment";
    case crush_lex::token_table::INLINECOMMENT:    return "inlinecomment";
    default:                                       return "UNK"; 
  }
}

void crush_lex::lexer::print_token(const token &token, std::ostream &output_stream){
  if(token.type == crush_lex::token_table::ERROR){
    output_stream << "[Error :: " << token.error_message << " at line :: " << token.error_line << " ]" << std::endl;
  }else{
    output_stream << "[ " << crush_lex::lexer::token_to_string(token.type) << ", " << token.lexeme << ", " << token.error_line << " ]" << std::endl;
  }
}
