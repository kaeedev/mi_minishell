#include "../includes/minishell.h"

/* Función auxiliar para imprimir resultados de tests */
void	print_test_result(char *test_name, int passed)
{
	if (passed)
	{
		ft_putstr_fd("✅ ", 1);
		ft_putstr_fd(test_name, 1);
		ft_putendl_fd(": PASSED", 1);
	}
	else
	{
		ft_putstr_fd("❌ ", 1);
		ft_putstr_fd(test_name, 1);
		ft_putendl_fd(": FAILED", 1);
	}
}

/* ========== TESTS DE TOKENIZACIÓN ========== */

/* Test básico de tokenización */
int	test_basic_tokenization(void)
{
	t_token	*tokens;
	int		success;
	
	// Test 1: Comando simple
	tokens = tokenize("echo hello");
	success = (tokens && tokens->type == TOKEN_WORD
		&& ft_strcmp(tokens->content, "echo") == 0
		&& tokens->next && tokens->next->type == TOKEN_WORD
		&& ft_strcmp(tokens->next->content, "hello") == 0);
	free_tokens(tokens);
	
	if (!success)
		return (0);
	
	// Test 2: Pipes
	tokens = tokenize("ls | grep txt");
	success = (tokens && tokens->next && tokens->next->type == TOKEN_PIPE);
	free_tokens(tokens);
	
	return (success);
}

/* Test de operators */
int	test_tokenize_operators(void)
{
	t_token	*tokens;
	int		success;
	
	// Test redirections
	tokens = tokenize("cat < input.txt > output.txt");
	success = (tokens && tokens->next && tokens->next->type == TOKEN_REDIRECT_IN
		&& tokens->next->next && tokens->next->next->next
		&& tokens->next->next->next->type == TOKEN_REDIRECT_OUT);
	free_tokens(tokens);
	
	if (!success)
		return (0);
	
	// Test heredoc
	tokens = tokenize("cat << EOF");
	success = (tokens && tokens->next && tokens->next->type == TOKEN_HEREDOC);
	free_tokens(tokens);
	
	return (success);
}

/* Test de quotes */
int	test_tokenize_quotes(void)
{
	t_token	*tokens;
	int		success;
	
	// Test comillas simples
	tokens = tokenize("echo 'hello world'");
	success = (tokens && tokens->next 
		&& ft_strcmp(tokens->next->content, "hello world") == 0);
	if (!success)
	{
		ft_putstr_fd("  ❌ Single quotes test failed. Got: '", 1);
		if (tokens && tokens->next && tokens->next->content)
			ft_putstr_fd(tokens->next->content, 1);
		else
			ft_putstr_fd("NULL", 1);
		ft_putendl_fd("' (expected: 'hello world')", 1);
	}
	free_tokens(tokens);
	
	if (!success)
		return (0);
	
	// Test comillas dobles
	tokens = tokenize("echo \"hello $USER\"");
	success = (tokens && tokens->next
		&& ft_strnstr(tokens->next->content, "$USER", ft_strlen(tokens->next->content)) != NULL);
	if (!success)
	{
		ft_putstr_fd("  ❌ Double quotes test failed. Got: '", 1);
		if (tokens && tokens->next && tokens->next->content)
			ft_putstr_fd(tokens->next->content, 1);
		else
			ft_putstr_fd("NULL", 1);
		ft_putendl_fd("' (expected to contain: '$USER')", 1);
	}
	free_tokens(tokens);
	
	return (success);
}

/* ========== TESTS DE PARSING ========== */

/* Test parsing básico */
int	test_basic_parsing(void)
{
	t_token	*tokens;
	t_cmd	*commands;
	int		success;
	
	tokens = tokenize("echo hello world");
	commands = parse_tokens(tokens);
	
	success = (commands && commands->args && commands->args[0]
		&& ft_strcmp(commands->args[0], "echo") == 0
		&& commands->args[1] && ft_strcmp(commands->args[1], "hello") == 0
		&& commands->args[2] && ft_strcmp(commands->args[2], "world") == 0);
	
	free_tokens(tokens);
	free_commands(commands);
	return (success);
}

/* Test parsing con pipes */
int	test_parse_pipes(void)
{
	t_token	*tokens;
	t_cmd	*commands;
	int		success;
	
	tokens = tokenize("ls -la | grep txt | wc -l");
	commands = parse_tokens(tokens);
	
	success = (commands && commands->next && commands->next->next
		&& ft_strcmp(commands->args[0], "ls") == 0
		&& ft_strcmp(commands->next->args[0], "grep") == 0
		&& ft_strcmp(commands->next->next->args[0], "wc") == 0);
	
	free_tokens(tokens);
	free_commands(commands);
	return (success);
}

/* Test parsing redirections */
int	test_parse_redirections(void)
{
	t_token	*tokens;
	t_cmd	*commands;
	int		success;
	
	tokens = tokenize("cat < input.txt > output.txt");
	commands = parse_tokens(tokens);
	
	success = (commands && commands->input_file && commands->output_file
		&& ft_strcmp(commands->input_file, "input.txt") == 0
		&& ft_strcmp(commands->output_file, "output.txt") == 0);
	
	free_tokens(tokens);
	free_commands(commands);
	return (success);
}

/* ========== TESTS DE VALIDACIÓN ========== */

/* Test validación sintaxis correcta */
int	test_valid_syntax(void)
{
	t_token	*tokens;
	int		success;
	
	// Comandos válidos
	tokens = tokenize("echo hello");
	success = validate_syntax(tokens);
	free_tokens(tokens);
	
	if (!success)
		return (0);
	
	tokens = tokenize("ls | grep txt");
	success = validate_syntax(tokens);
	free_tokens(tokens);
	
	return (success);
}

/* Test validación sintaxis incorrecta */
int	test_invalid_syntax(void)
{
	t_token	*tokens;
	int		success;
	
	// Pipe al inicio (inválido)
	tokens = tokenize("| echo hello");
	success = !validate_syntax(tokens); // Debe ser falso
	free_tokens(tokens);
	
	if (!success)
		return (0);
	
	// Pipe al final (inválido)
	tokens = tokenize("echo hello |");
	success = !validate_syntax(tokens); // Debe ser falso
	free_tokens(tokens);
	
	if (!success)
		return (0);
	
	// Redirections sin archivo (inválido)
	tokens = tokenize("echo >");
	success = !validate_syntax(tokens); // Debe ser falso
	free_tokens(tokens);
	
	return (success);
}

/* ========== EJECUTORES DE TESTS POR MÓDULO ========== */

/* Ejecuta todos los tests de tokenización */
int	run_tokenization_tests(void)
{
	int	tests_passed;
	int	total_tests;
	int	test_result;
	
	ft_putendl_fd("🔄 Starting Tokenization Tests...", 1);
	ft_putendl_fd("", 1);
	
	total_tests = 0;
	tests_passed = 0;
	
	// Test básico
	total_tests++;
	test_result = test_basic_tokenization();
	print_test_result("Basic Tokenization", test_result);
	tests_passed += test_result;
	
	// Test operators
	total_tests++;
	test_result = test_tokenize_operators();
	print_test_result("Tokenize Operators", test_result);
	tests_passed += test_result;
	
	// Test quotes
	total_tests++;
	test_result = test_tokenize_quotes();
	print_test_result("Tokenize Quotes", test_result);
	tests_passed += test_result;
	
	// Resumen
	ft_putendl_fd("", 1);
	ft_putstr_fd("📊 Tokenization Tests Summary: ", 1);
	ft_putnbr_fd(tests_passed, 1);
	ft_putstr_fd("/", 1);
	ft_putnbr_fd(total_tests, 1);
	ft_putendl_fd(" tests passed", 1);
	
	if (tests_passed == total_tests)
		ft_putendl_fd("🎉 All tokenization tests PASSED!", 1);
	else
		ft_putendl_fd("⚠️  Some tokenization tests FAILED!", 1);
	
	return (tests_passed == total_tests);
}

/* Ejecuta todos los tests de parsing */
int	run_parsing_tests(void)
{
	int	tests_passed;
	int	total_tests;
	int	test_result;
	
	ft_putendl_fd("🔄 Starting Parsing Tests...", 1);
	ft_putendl_fd("", 1);
	
	total_tests = 0;
	tests_passed = 0;
	
	// Test básico
	total_tests++;
	test_result = test_basic_parsing();
	print_test_result("Basic Parsing", test_result);
	tests_passed += test_result;
	
	// Test pipes
	total_tests++;
	test_result = test_parse_pipes();
	print_test_result("Parse Pipes", test_result);
	tests_passed += test_result;
	
	// Test redirections
	total_tests++;
	test_result = test_parse_redirections();
	print_test_result("Parse Redirections", test_result);
	tests_passed += test_result;
	
	// Resumen
	ft_putendl_fd("", 1);
	ft_putstr_fd("📊 Parsing Tests Summary: ", 1);
	ft_putnbr_fd(tests_passed, 1);
	ft_putstr_fd("/", 1);
	ft_putnbr_fd(total_tests, 1);
	ft_putendl_fd(" tests passed", 1);
	
	if (tests_passed == total_tests)
		ft_putendl_fd("🎉 All parsing tests PASSED!", 1);
	else
		ft_putendl_fd("⚠️  Some parsing tests FAILED!", 1);
	
	return (tests_passed == total_tests);
}

/* Ejecuta todos los tests de validación */
int	run_validation_tests(void)
{
	int	tests_passed;
	int	total_tests;
	int	test_result;
	
	ft_putendl_fd("🔄 Starting Validation Tests...", 1);
	ft_putendl_fd("", 1);
	
	total_tests = 0;
	tests_passed = 0;
	
	// Test sintaxis válida
	total_tests++;
	test_result = test_valid_syntax();
	print_test_result("Valid Syntax", test_result);
	tests_passed += test_result;
	
	// Test sintaxis inválida
	total_tests++;
	test_result = test_invalid_syntax();
	print_test_result("Invalid Syntax Detection", test_result);
	tests_passed += test_result;
	
	// Resumen
	ft_putendl_fd("", 1);
	ft_putstr_fd("📊 Validation Tests Summary: ", 1);
	ft_putnbr_fd(tests_passed, 1);
	ft_putstr_fd("/", 1);
	ft_putnbr_fd(total_tests, 1);
	ft_putendl_fd(" tests passed", 1);
	
	if (tests_passed == total_tests)
		ft_putendl_fd("🎉 All validation tests PASSED!", 1);
	else
		ft_putendl_fd("⚠️  Some validation tests FAILED!", 1);
	
	return (tests_passed == total_tests);
}

/* Función principal que ejecuta todos los tests del sistema */
int	run_development_tests(void)
{
	int	total_modules;
	int	modules_passed;
	
	ft_putendl_fd("", 1);
	ft_putendl_fd("🧪 === MINISHELL COMPREHENSIVE TESTING ===", 1);
	ft_putendl_fd("", 1);
	
	total_modules = 0;
	modules_passed = 0;
	
	// Test 1: Sistema de tokenización
	total_modules++;
	ft_putendl_fd("📋 MODULE 1: Tokenization System", 1);
	ft_putendl_fd("" "==================================", 1);
	if (run_tokenization_tests())
		modules_passed++;
	
	ft_putendl_fd("", 1);
	ft_putendl_fd("" "--------------------------------------", 1);
	
	// Test 2: Sistema de parsing
	total_modules++;
	ft_putendl_fd("📋 MODULE 2: Parsing System", 1);
	ft_putendl_fd("" "============================", 1);
	if (run_parsing_tests())
		modules_passed++;
	
	ft_putendl_fd("", 1);
	ft_putendl_fd("" "--------------------------------------", 1);
	
	// Test 3: Sistema de validación
	total_modules++;
	ft_putendl_fd("📋 MODULE 3: Validation System", 1);
	ft_putendl_fd("" "===============================", 1);
	if (run_validation_tests())
		modules_passed++;
	
	ft_putendl_fd("", 1);
	ft_putendl_fd("" "--------------------------------------", 1);
	
	// Test 4: Sistema de expansión de variables
	total_modules++;
	ft_putendl_fd("📋 MODULE 4: Variable Expansion System", 1);
	ft_putendl_fd("" "======================================", 1);
	if (run_expansion_tests())
		modules_passed++;
	
	ft_putendl_fd("", 1);
	ft_putendl_fd("" "--------------------------------------", 1);
	
	// Resumen final
	ft_putendl_fd("", 1);
	ft_putendl_fd("🎯 === FINAL TEST SUMMARY ===", 1);
	ft_putstr_fd("Modules tested: ", 1);
	ft_putnbr_fd(modules_passed, 1);
	ft_putstr_fd("/", 1);
	ft_putnbr_fd(total_modules, 1);
	ft_putendl_fd("", 1);
	
	if (modules_passed == total_modules)
	{
		ft_putendl_fd("🎉 ALL MODULES PASSED! Minishell is ready!", 1);
		return (1);
	}
	else
	{
		ft_putendl_fd("⚠️  Some modules failed. Check the output above.", 1);
		return (0);
	}
}

/* Crea un contexto de prueba con variables de entorno simuladas */
t_expand_context	*create_test_context(void)
{
	static char	*test_env[] = {
		"USER=testuser",
		"HOME=/home/testuser", 
		"PATH=/usr/bin:/bin",
		"SHELL=/bin/bash",
		"EMPTY=",
		NULL
	};
	
	return (init_expand_context(test_env, 42));
}

/* Prueba básica de expansión de variables */
int	test_basic_expansion(void)
{
	t_expand_context	*ctx;
	char				*result;
	int					success;
	
	ctx = create_test_context();
	if (!ctx)
		return (0);
		
	// Prueba variable normal
	result = expand_string("$USER", ctx);
	success = (result && ft_strcmp(result, "testuser") == 0);
	free(result);
	
	if (!success)
	{
		free_expand_context(ctx);
		return (0);
	}
	
	// Prueba variable con texto
	result = expand_string("Hello $USER!", ctx);
	success = (result && ft_strcmp(result, "Hello testuser!") == 0);
	free(result);
	
	free_expand_context(ctx);
	return (success);
}

/* Prueba expansión con comillas */
int	test_quotes_expansion(void)
{
	t_expand_context	*ctx;
	char				*result;
	int					success;
	
	ctx = create_test_context();
	if (!ctx)
		return (0);
		
	// Comillas simples - NO expansión
	result = expand_string("'$USER'", ctx);
	success = (result && ft_strcmp(result, "'$USER'") == 0);
	free(result);
	
	if (!success)
	{
		free_expand_context(ctx);
		return (0);
	}
	
	// Comillas dobles - SÍ expansión
	result = expand_string("\"$USER\"", ctx);
	success = (result && ft_strcmp(result, "\"testuser\"") == 0);
	free(result);
	
	free_expand_context(ctx);
	return (success);
}

/* Prueba variables especiales */
int	test_special_variables(void)
{
	t_expand_context	*ctx;
	char				*result;
	int					success;
	
	ctx = create_test_context();
	if (!ctx)
		return (0);
		
	// Variable exit status
	result = expand_string("$?", ctx);
	success = (result && ft_strcmp(result, "42") == 0);
	free(result);
	
	free_expand_context(ctx);
	return (success);
}

/* Prueba casos extremos */
int	test_edge_cases(void)
{
	t_expand_context	*ctx;
	char				*result;
	int					success;
	
	ctx = create_test_context();
	if (!ctx)
		return (0);
		
	// Variable inexistente
	result = expand_string("$NONEXISTENT", ctx);
	success = (result && ft_strcmp(result, "") == 0);
	if (!success)
	{
		ft_putstr_fd("  ❌ Test 1 failed: $NONEXISTENT -> '", 1);
		if (result)
			ft_putstr_fd(result, 1);
		else
			ft_putstr_fd("NULL", 1);
		ft_putendl_fd("' (expected: '')", 1);
	}
	free(result);
	
	if (!success)
	{
		free_expand_context(ctx);
		return (0);
	}
	
	// String vacío
	result = expand_string("", ctx);
	success = (result && ft_strcmp(result, "") == 0);
	if (!success)
	{
		ft_putstr_fd("  ❌ Test 2 failed: '' -> '", 1);
		if (result)
			ft_putstr_fd(result, 1);
		else
			ft_putstr_fd("NULL", 1);
		ft_putendl_fd("' (expected: '')", 1);
	}
	free(result);
	
	if (!success)
	{
		free_expand_context(ctx);
		return (0);
	}
	
	// $ solo sin variable
	result = expand_string("$", ctx);
	success = (result && ft_strcmp(result, "$") == 0);
	if (!success)
	{
		ft_putstr_fd("  ❌ Test 3 failed: '$' -> '", 1);
		if (result)
			ft_putstr_fd(result, 1);
		else
			ft_putstr_fd("NULL", 1);
		ft_putendl_fd("' (expected: '$')", 1);
	}
	free(result);
	
	free_expand_context(ctx);
	return (success);
}

/* Crea un comando de prueba */
t_cmd	*create_test_command(void)
{
	t_cmd	*cmd;
	
	cmd = create_empty_command();
	if (!cmd)
		return (NULL);
		
	// Simular argumentos con variables
	cmd->args = malloc(sizeof(char *) * 4);
	if (!cmd->args)
	{
		free(cmd);
		return (NULL);
	}
	
	cmd->args[0] = ft_strdup("echo");
	cmd->args[1] = ft_strdup("$USER");
	cmd->args[2] = ft_strdup("lives in $HOME");
	cmd->args[3] = NULL;
	
	// Simular archivos con variables
	cmd->input_file = ft_strdup("$HOME/input.txt");
	cmd->output_file = ft_strdup("/tmp/$USER.log");
	
	return (cmd);
}

/* Prueba expansión de comando completo */
int	test_command_expansion(void)
{
	t_expand_context	*ctx;
	t_cmd				*cmd;
	int					success;
	
	ctx = create_test_context();
	cmd = create_test_command();
	if (!ctx || !cmd)
		return (0);
		
	// Expandir comando
	expand_command_args(cmd, ctx);
	
	// Verificar argumentos expandidos
	success = (cmd->args[1] && ft_strcmp(cmd->args[1], "testuser") == 0);
	success = success && (cmd->args[2] && 
		ft_strcmp(cmd->args[2], "lives in /home/testuser") == 0);
	
	// Verificar archivos expandidos  
	success = success && (cmd->input_file && 
		ft_strcmp(cmd->input_file, "/home/testuser/input.txt") == 0);
	success = success && (cmd->output_file && 
		ft_strcmp(cmd->output_file, "/tmp/testuser.log") == 0);
	
	free_commands(cmd);
	free_expand_context(ctx);
	return (success);
}

/* Ejecuta todas las pruebas del sistema de expansión */
int	run_expansion_tests(void)
{
	int	tests_passed;
	int	total_tests;
	int	test_result;
	
	ft_putendl_fd("🔄 Starting Variable Expansion Tests...", 1);
	ft_putendl_fd("", 1);
	
	total_tests = 0;
	tests_passed = 0;
	
	// Prueba básica
	total_tests++;
	test_result = test_basic_expansion();
	print_test_result("Basic Variable Expansion", test_result);
	tests_passed += test_result;
	
	// Prueba comillas
	total_tests++;
	test_result = test_quotes_expansion();
	print_test_result("Quote Handling", test_result);
	tests_passed += test_result;
	
	// Prueba variables especiales
	total_tests++;
	test_result = test_special_variables();
	print_test_result("Special Variables ($?, $$)", test_result);
	tests_passed += test_result;
	
	// Prueba casos extremos
	total_tests++;
	test_result = test_edge_cases();
	print_test_result("Edge Cases", test_result);
	tests_passed += test_result;
	
	// Prueba comando completo
	total_tests++;
	test_result = test_command_expansion();
	print_test_result("Complete Command Expansion", test_result);
	tests_passed += test_result;
	
	// Resumen
	ft_putendl_fd("", 1);
	ft_putstr_fd("📊 Expansion Tests Summary: ", 1);
	ft_putnbr_fd(tests_passed, 1);
	ft_putstr_fd("/", 1);
	ft_putnbr_fd(total_tests, 1);
	ft_putendl_fd(" tests passed", 1);
	
	if (tests_passed == total_tests)
		ft_putendl_fd("🎉 All expansion tests PASSED!", 1);
	else
		ft_putendl_fd("⚠️  Some expansion tests FAILED!", 1);
	
	return (tests_passed == total_tests);
}