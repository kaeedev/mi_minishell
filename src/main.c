/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: luviso-p <luviso-p@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/17 20:00:00 by luviso-p          #+#    #+#             */
/*   Updated: 2025/10/31 12:37:21 by luviso-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"
#include <readline/readline.h>
#include <readline/history.h>

/* Variable global para el exit status */
int	g_exit_status = 0;

/* Función para imprimir los comandos parseados y expandidos */
void	print_commands(t_cmd *commands)
{
	t_cmd	*current;
	int		cmd_num;
	int		arg_num;

	current = commands;
	cmd_num = 0;
	
	printf("\n=== PARSED & EXPANDED COMMANDS ===\n");
	while (current)
	{
		printf("Command %d:\n", cmd_num);
		
		// Argumentos
		if (current->args)
		{
			printf("  Args: ");
			arg_num = 0;
			while (current->args[arg_num])
			{
				printf("\"%s\" ", current->args[arg_num]);
				arg_num++;
			}
			printf("\n");
		}
		
		// Redirections
		if (current->input_file)
			printf("  Input: %s\n", current->input_file);
		if (current->output_file)
			printf("  Output: %s (append: %d)\n", 
					current->output_file, current->append_mode);
		if (current->heredoc_delimiter)
			printf("  Heredoc: %s\n", current->heredoc_delimiter);
			
		current = current->next;
		cmd_num++;
		if (current)
			printf("  |\n");  // Indica pipe
	}
	printf("===============================\n\n");
}

/* Procesa una línea de input del usuario */
void	process_input_line(char *input, char **envp)
{
	t_token	*tokens;
	t_cmd	*commands;
	
	if (!input || ft_strlen(input) == 0)
		return;
		
	// Añadir a history
	add_history(input);
	
	// 1. Tokenización
	tokens = tokenize(input);
	if (!tokens)
	{
		printf("Error: Failed to tokenize input\n");
		return;
	}
	
	// 2. Parsing + Expansión
	commands = parse_and_expand(tokens, envp, g_exit_status);
	free_tokens(tokens);
	
	if (!commands)
	{
		printf("Error: Failed to parse command\n");
		return;
	}
	
	// 3. Debug: Mostrar comandos parseados
	print_commands(commands);
	
	// 4. TODO: Aquí iría la ejecución
	printf("📝 TODO: Execute commands here\n");
	
	// 5. Limpiar
	free_commands(commands);
}

/* Función principal del minishell */
int	main(int argc, char **argv, char **envp)
{
	char	*input;
	
	(void)argc;
	(void)argv;
	
	// Banner de bienvenida
	printf("╔══════════════════════════════════════╗\n");
	printf("║          🐚 MINISHELL 🐚             ║\n");
	printf("║     42 School - Variable Expansion   ║\n");
	printf("╚══════════════════════════════════════╝\n\n");
	
	// Tests de desarrollo (comentar en producción)
	// run_development_tests();
	
	// Loop principal del shell
	while (1)
	{
		// Prompt personalizado con status
		char prompt[50];
		snprintf(prompt, sizeof(prompt), "minishell[%d]$ ", g_exit_status);
		
		// Leer input del usuario
		input = readline(prompt);
		
		// Manejar EOF (Ctrl+D)
		if (!input)
		{
			printf("\nGoodbye! 👋\n");
			break;
		}
		
		// Manejar comando "exit"
		if (ft_strcmp(input, "exit") == 0)
		{
			free(input);
			printf("Goodbye! 👋\n");
			break;
		}
		
		// Procesar input
		process_input_line(input, envp);
		
		// Limpiar
		free(input);
	}
	
	// Limpiar readline
	clear_history();
	
	return (g_exit_status);
}
