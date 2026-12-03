#pragma once

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "ConfigGenerator.hpp"
#include "CoverageMode.hpp"
#include "GenerationEligibility.hpp"
#include "framework/Generator.hpp"
#include "Report.hpp"
#include "RunStats.hpp"
#include "clang/AST/Decl.h"
#include "clang/AST/DeclCXX.h"
#include "clang/ASTMatchers/ASTMatchFinder.h"

class ASKGen : public clang::ast_matchers::MatchFinder::MatchCallback {
public:
    explicit ASKGen(bool ruleDataEnabled = false, unsigned ruleMaxCases = 3,
                    Report *reporter = nullptr, RunStats *stats = nullptr,
                    CoverageMode coverageMode = CoverageMode::Balanced);

    virtual void
    run(const clang::ast_matchers::MatchFinder::MatchResult &Result);

	~ASKGen();

private:
    void apply_FD1(const clang::ast_matchers::MatchFinder::MatchResult &Result);
    void apply_MD1(const clang::ast_matchers::MatchFinder::MatchResult &Result);
    void apply_CC1(const clang::ast_matchers::MatchFinder::MatchResult &Result);

    void apply_DG1(const clang::ast_matchers::MatchFinder::MatchResult &Result);

    void generateReadMethod(Generator &testGen,
                            const std::vector<InfoVariable> &variables);
    void generateReadMethod(Generator &testGen,
                            const std::vector<InfoType> &types);
    void generateReadMethod(Generator &testGen, const InfoVariable &variable);
    void generateReadMethod(Generator &testGen, const InfoType &type);

    std::vector<InfoVariable>
    getParameters(const std::vector<clang::ParmVarDecl *> &params);

    unsigned generateTest(Generator &, ConfigGenerator &,
                      const clang::FunctionDecl *UT);
    unsigned generateTest(Generator &, ConfigGenerator &,
                      const clang::CXXMethodDecl *UT);
    unsigned generateTest(Generator &, ConfigGenerator &,
                      const clang::CXXConstructorDecl *UT);

    std::shared_ptr<Generator> getGenerator(const std::string &target,
                                            const std::string &targetQualifiedName,
                                            const std::string &filePath,
                                            bool isFromClass = false);
    std::shared_ptr<ConfigGenerator>
    getConfigGenerator(const std::string &target);

    void collectRuleValuesFromFunction(const clang::FunctionDecl *FD);
    void addRuleValues(const clang::FunctionDecl *FD,
                       const clang::ParmVarDecl *param,
                       clang::BinaryOperatorKind opcode,
                       long long literalValue);
    void addRuleValuesForParamName(
        const clang::FunctionDecl *FD, const std::string &paramName,
        const std::vector<long long> &candidates);
    void addRuleValuesForParam(const clang::FunctionDecl *FD,
                               const clang::ParmVarDecl *param,
                               const std::vector<long long> &candidates);
    void setRuleValuesForParam(const clang::FunctionDecl *FD,
                               const clang::ParmVarDecl *param,
                               const std::vector<long long> &candidates);
    void setRuleValuesForParamName(
        const clang::FunctionDecl *FD, const std::string &paramName,
        const std::vector<long long> &candidates);
    void addAssignmentRuleValues(const clang::FunctionDecl *FD,
                                 const clang::ParmVarDecl *param,
                                 long long assignedValue);
    void addStringRuleValuesForParamName(
        const clang::FunctionDecl *FD, const std::string &paramName,
        const std::vector<std::string> &candidates);

    unsigned applyRuleValues(Generator &, ConfigGenerator &,
                             const clang::FunctionDecl *UT,
                             const std::string &testName);
    unsigned computeRuleInvocationLimit(
        const std::map<std::string, std::vector<long long>> &rulesForFunction) const;
    std::map<std::string, std::vector<long long>> selectRepresentativeRuleValues(
        const std::map<std::string, std::vector<long long>> &rulesForFunction) const;

    void recordGeneratedResult(const std::string &kind,
                               const std::string &entityName,
                               ReportEntry &entry, unsigned testCases);
    void recordSkippedResult(const std::string &kind,
                             const std::string &entityName,
                             ReportEntry &entry, const std::string &reasonCode,
                             const std::string &detail);
    ReportEntry makeReportEntry(const std::string &kind, const std::string &name,
                                const std::string &qualifiedName,
                                const std::string &filePath, unsigned line,
                                unsigned column, const std::string &target,
                                bool isClass,
                                const std::string &signature) const;

    bool ruleDataEnabled = false;
    unsigned ruleMaxCases = 3;
    CoverageMode coverageMode = CoverageMode::Balanced;
    std::map<std::string, std::map<std::string, std::vector<long long>>> ruleValues;
    std::map<std::string, std::map<std::string, std::vector<std::string>>>
        ruleStringValues;

    std::map<std::string, int> function_occurrences;

    std::map<std::string, std::shared_ptr<Generator>> generators;
    std::map<std::string, std::shared_ptr<ConfigGenerator>> configGenerators;

    Report *reporter = nullptr;
    RunStats *stats = nullptr;
};
