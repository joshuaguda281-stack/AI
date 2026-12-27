from chatterbot import ChatBot  
from chatterbot.trainers import ChatterBotCorpusTrainer  
chatbot = ChatBot('TechSupportBot')  
trainer = ChatterBotCorpusTrainer(chatbot)  
trainer.train("chatterbot.corpus.english")  
response = chatbot.get_response("What is Python programming?")  
print(response)  