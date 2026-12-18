#include<iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <vector>
#include <map>
#include <set>

std::map<std::string, std::vector<std::string>> classes {
{"Expr",{
            "Binary   : std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right",
            "Grouping : std::shared_ptr<Expr> expression",
            "Literal  : Token value",
            "Unary    : Token op, std::shared_ptr<Expr> right",
            "Call     : std::shared_ptr<Expr> callee, Token paren, std::vector<std::shared_ptr<Expr>> arguments",
            "Variable : Token name",
            "Assign   : Token name, std::shared_ptr<Expr> value",
            "Logical  : std::shared_ptr<Expr> left, Token op, std::shared_ptr<Expr> right"
            }
    }, 
{"Stmt",{
            "Expression : std::shared_ptr<Expr> expression",
            "Function   : Token name, std::vector<Token> params, std::vector<std::shared_ptr<Stmt>> body",
            "If         : std::shared_ptr<Expr> condition, std::shared_ptr<Stmt> thenBranch, std::optional<std::shared_ptr<Stmt>> elseBranch",
            "While      : std::shared_ptr<Expr> condition, std::shared_ptr<Stmt> body",
            "Block      : std::vector<std::shared_ptr<Stmt>> statements",
            "Print      : std::shared_ptr<Expr> expression",
            "Return     : Token keyword, std::shared_ptr<Expr> value",
            "Var        : Token name, std::shared_ptr<Expr> initializer"
            }
    }
};

std::set<std::string> nonConst = {"Assign", "Var", "Block", "Function"};

std::vector<std::string> Stmt = {
      "Expression : std::shared_ptr<Expr> expression",
      "Print      : std::shared_ptr<Expr> expression"
};

std::string to_upper(std::string str){
    std::string upper = "";
    for (char c : str){
        upper += std::toupper(c);
    }
    return upper;
}

std::string to_lower(std::string str){
    std::string upper = "";
    for (char c : str){
        upper += std::tolower(c);
    }
    return upper;
}

std::vector<std::string> split(std::string str, std::string token){
    std::vector<std::string>result;
    while(str.size()){
        int index = str.find(token);
        if(index!=std::string::npos){
            if(index > token.size()){
                result.push_back(str.substr(0,index));
            }
            str = str.substr(index+token.size());
        }else{
            result.push_back(str);
            str = "";
        }
    }
    return result;
}

std::string strip(std::string str){
    str.erase(std::remove(str.begin(), str.end(), ' '), str.end());
    return str;

}

std::vector<std::vector<std::string>> splitAttributes(std::string str){
    std::vector<std::vector<std::string>> attributes;

    for (std::string typeAttribute : split(str, ",")){
        std::vector<std::string> sep = split(typeAttribute, " ");
        attributes.push_back({strip(sep[0]), strip(sep[1])});
    }

    return attributes;
}

void generateDerived(std::ostream& output, std::string& baseName, std::string& derivedName, std::vector<std::vector<std::string>>& attributes){
    
    output << "class " + derivedName + baseName + " : public " + baseName + "{\n";
    output << "    public:\n";
    // Attributes
    for (std::vector<std::string> attribute: attributes){
        output << "    const " + attribute[0] + " " + attribute[1] +";\n";
    }

    //Constructor
    output << "    " + derivedName + baseName;
    if (attributes.size() > 0){
        std::string memberInitialization = "";
        std::string classConstructorParameters = "";
        for (std::vector<std::string> attribute: attributes){
            if (memberInitialization.size() > 0) memberInitialization += ", ";
            if (classConstructorParameters.size() > 0) classConstructorParameters += ", ";
            classConstructorParameters += attribute[0] + " " + attribute[1];
            memberInitialization += attribute[1] + "(" + attribute[1] + ")";
        }
        output << "(" + classConstructorParameters + "):\n";
        output << "    " + memberInitialization + "\n";
    } else {
        output << "()";
    }
    output << "    {}\n";

    // Methods
    output << "    std::any accept(std::shared_ptr<Visitor> visitor) const  override;\n";
    output << "};\n\n";

}



void defineAstCpp(std::ostream& output, std::string baseName, std::unordered_map<std::string, std::vector<std::vector<std::string>>>& types){
    output << "#include \""+ baseName + ".h" + "\"\n\n";

    std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator it = types.begin();
    while (it != types.end()){
        std::string typeName = it->first;
        output << "std::any " + typeName + baseName + "::accept(std::shared_ptr<Visitor> visitor) const{\n";
        output<< "     return visitor->visit"+ typeName + baseName + "(this);\n};\n";
        it++;
    }

}

void defineAstHeader(std::ostream& output, std::string baseName, std::unordered_map<std::string, std::vector<std::vector<std::string>>>& types){

    output << "class " + baseName + " {\n";
    output << "    public:\n";
    output << "    virtual std::any accept(std::shared_ptr<Visitor> visitor) const = 0;\n";
    output << "};\n\n";
    
    
    std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator it = types.begin();
    while (it != types.end()){
        std::string typeName = it->first;
        std::vector<std::vector<std::string>> typeAttributes = it->second;
        generateDerived(output,baseName, typeName, typeAttributes);
        it++;
    }
    output << "\n\n";
    output << "\n\n";
    
}

std::unordered_map<std::string, std::vector<std::vector<std::string>>> getDerivedClasses(std::vector<std::string> classConfigs){

    std::unordered_map<std::string, std::vector<std::vector<std::string>>> typeInfo;
    for (std::string str: classConfigs){
        std::string type = strip(str.substr(0,str.find(':')));
        std::vector<std::vector<std::string>> attributes = splitAttributes(str.substr(str.find(':') + 1, str.size()));
        typeInfo[type] = attributes;
    }

    return typeInfo;
    
}

void defineAst(std::string outputDir){

        std::string headerPath = outputDir + "Ast.h";
        std::ofstream headerFile(headerPath, std::ios::out);

        headerFile << "#ifndef AST_H\n";
        headerFile << "#define AST_H\n";
        headerFile << "#include \"Token.h\"\n";
        headerFile << "#include <any>\n";
        headerFile << "class Visitor; \n\n";
        
        std::vector<std::pair<std::string,std::unordered_map<std::string, std::vector<std::vector<std::string>>>>> typeInfo;
        
        std::map<std::string, std::vector<std::string>>::iterator it;
        for (it = classes.begin(); it != classes.end(); it++){
            std::string baseName = it->first;
            std::unordered_map<std::string, std::vector<std::vector<std::string>>> derivedTypeInfo = getDerivedClasses(it->second);
            typeInfo.push_back({baseName, derivedTypeInfo});
        }
        
        
        for (auto type : typeInfo){
            std::string baseName = type.first;
            defineAstHeader(headerFile, baseName, type.second);            
        }

        headerFile << "class Visitor{\n";
        headerFile << "   public:\n";
        
        for (auto type : typeInfo){
            std::string baseName = type.first;
            std::string baseNameLower = to_lower(baseName);
            std::unordered_map<std::string, std::vector<std::vector<std::string>>> types = type.second;
            std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator typeIt;
            for(typeIt = types.begin(); typeIt!= types.end(); typeIt++){
                std::string typeName = typeIt->first;
                headerFile << "    virtual std::any visit" + typeName + baseName + "(const " + typeName  + baseName + "* "+ baseNameLower + ")";
                if(nonConst.find(typeName) == nonConst.end()){
                    headerFile << " const";
                }
                headerFile << " = 0;\n";
            }          
        }

        headerFile << "};\n\n";
        headerFile << "#endif";
        headerFile.close();

        std::string cppPath = outputDir + "Ast.cpp";
        std::ofstream cppFile(cppPath, std::ios::out);
        cppFile << "#include \"Ast.h\"\n\n";
        for (auto type : typeInfo){
            std::string baseName = type.first;
            std::unordered_map<std::string, std::vector<std::vector<std::string>>> types = type.second;
            std::unordered_map<std::string, std::vector<std::vector<std::string>>>::iterator typeIt;
            for(typeIt = types.begin(); typeIt!= types.end(); typeIt++){
                std::string typeName = typeIt->first;
                    cppFile << "std::any " + typeName + baseName + "::accept(std::shared_ptr<Visitor> visitor) const{\n";
                    cppFile << "     return visitor->visit"+ typeName + baseName + "(this);\n};\n";
            }   
        }
        cppFile.close();
};

int main(int argc, char* argv[]){
    
    
    if (argc == 3 ){
        std::string baseName = argv[2];
        std::unordered_map<std::string, std::vector<std::vector<std::string>>> typeInfo = getDerivedClasses(classes[baseName]);
        defineAstHeader(std::cout, baseName, typeInfo);
        defineAstCpp(std::cout, baseName, typeInfo);
    } else {
        defineAst( "../lox-cpp/");
    }
}

